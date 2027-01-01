#!/bin/sh
# SPDX-License-Identifier: MIT
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
# The release zips of the named plug-ins (none named: all in effects.txt), for tools/make_panels.py: build/zips/NAME.zip.
# Each release has one named for the MPC SDK, with the plug-in's skin in it. Needs gh.
set -e
cd "$(dirname "$0")/.."
mkdir -p build/zips
if [ "$1" = one ]; then
    [ "$(cat "build/zips/$2.tag" 2>/dev/null)" = "$4" ] && exit
    gh release download "$4" -R "$3" -p '*-mpc-sdk.zip' -O "build/zips/$2.zip" --clobber
    echo "$4" > "build/zips/$2.tag"
    exit
fi
want=" $* "
grep -v '^#' effects.txt | while read -r n repo tag; do
    [ -n "$n" ] || continue
    case "$want" in '  '|*" $n "*) echo "$n $repo $tag";; esac
done | xargs -P 8 -L 1 sh tools/zips.sh one
