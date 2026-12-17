#!/bin/sh
# SPDX-License-Identifier: MIT
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
# Builds an effect from build/upstream for this computer, for checks and pictures only.
#   native.sh NAME effect    build/NAME/effect.so
#   native.sh NAME params    build/NAME/params.tsv, its parameter list (tools/params.cpp)
# An effect has one .cpp, not always named as its repository.
set -e
p=$1
framework=build/upstream/mpc-sdk/framework
for f in "build/upstream/$p"/src/*.cpp; do source=$f; done
mkdir -p "build/$p"
libs=
if grep -rqs 'include <opus.h>' "build/upstream/$p/src"; then libs="$(pkg-config --cflags --libs opus)"; fi # The Lost Hertz
if [ "$2" = effect ]; then
    ${CXX:-c++} -std=c++17 -O2 -w -shared -fPIC -I"$framework" "$source" $libs -o "build/$p/effect.so"
else
    class=$(sed -nE 's/^class +([A-Za-z0-9_]+) *(final)? *: *public +mpc::Plugin.*/\1/p' "$source")
    ${CXX:-c++} -std=c++17 -O1 -w -I"$framework" -I. -DEFFECT="\"$source\"" -DEFFECT_CLASS="$class" tools/params.cpp $libs -o "build/$p/params"
    "build/$p/params" > "build/$p/params.tsv"
fi
