#!/bin/sh
# SPDX-License-Identifier: MIT
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
# Builds a plug-in from build/upstream for this computer, for checks and pictures only.
#   native.sh NAME effect    build/NAME/effect.so
#   native.sh NAME params    build/NAME/params.tsv, its parameter list (tools/params.cpp), and words.tsv, the same with kinds and words
# A plug-in has one .cpp, not always named as its repository.
set -e
p=$1
up=build/upstream/$p
for f in "$up"/src/*.cpp; do source=$f; done
mkdir -p "build/$p"
# Revolver has the one copy of a header that several plug-ins share.
flags="-std=c++17 -w -Ibuild/upstream/mpc-sdk/framework -idirafter build/upstream/Revolver/src"
if grep -rqs 'include <opus.h>' "$up/src"; then flags="$flags $(pkg-config --cflags --libs opus)"; fi # The Lost Hertz
if [ "$2" = effect ]; then
    ${CXX:-c++} -O2 -shared -fPIC "$source" $flags -o "build/$p/effect.so"
else
    class=$(sed -nE 's/^ *(GC|MPC)_PLUGIN_ENTRY *\( *([A-Za-z0-9_:]+) *\).*/\2/p' "$source" | tail -1)
    [ -n "$class" ] || class=$(sed -nE 's/^ *class +([A-Za-z0-9_]+) *(final)? *: *public +(mpc::)?Plugin.*/\1/p' "$source" | head -1)
    ${CXX:-c++} -O1 -I. -DPANEL_SOURCE="\"$source\"" -DPANEL_CLASS="$class" tools/params.cpp $flags -o "build/$p/params"
    "build/$p/params" words > "build/$p/words.tsv"
    "build/$p/params" > "build/$p/params.tsv"
fi
