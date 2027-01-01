#!/bin/sh
# SPDX-License-Identifier: MIT
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
# Every page of one panel, run against the real effect: pictures/<name>/<page>.png, and strip.png. Settings for the
# pictures, as sample-preview steps, are in panels/<name>/picture-steps.txt.
set -e
p=$1
dir=build/$p
mkdir -p "$dir/package" "$dir/out" "$dir/strip" "pictures/$p"
cp "panels/$p/screen.json" "$dir/package/screen.json"
rm -f "$dir/package/screen-aarch64.so" # macOS kills a library written over in place
cp "$dir/panel.so" "$dir/package/screen-aarch64.so"
steps=
if [ -f "panels/$p/picture-steps.txt" ]; then steps=$(cat "panels/$p/picture-steps.txt"); fi
set -- $steps
before=$#
pages=$(grep -cE '^    \{"[^"]+", Side::' "panels/$p/panel.cpp" || true)
[ "$pages" -gt 0 ] || pages=5 # MoodRing's, the one panel not on the kit
plus=
i=1
while [ "$i" -lt "$pages" ]; do plus="$plus plus"; i=$((i + 1)); done
# Picture 0 is before any step, then one after each. The file pages list this computer's drives: none of them in a picture.
quiet=
if command -v sandbox-exec > /dev/null; then quiet="sandbox-exec -f tools/no-drives.sb"; fi
$quiet sdk/build/sample-preview "$dir/effect.so" "$dir/out" --companion "$dir/package" $steps $plus > "$dir/preview.log"
$quiet sdk/build/sample-preview "$dir/effect.so" "$dir/strip" --companion "$dir/package" $steps strip > "$dir/strip.log"
if grep '^stopped=' "$dir/preview.log" "$dir/strip.log"; then exit 1; fi
i=0
while [ "$i" -lt "$pages" ]; do cp "$dir/out/$((before + i)).png" "pictures/$p/$((i + 1)).png"; i=$((i + 1)); done
cp "$dir/strip/$((before + 1)).png" "pictures/$p/strip.png"
while [ -f "pictures/$p/$((i + 1)).png" ]; do rm "pictures/$p/$((i + 1)).png"; i=$((i + 1)); done # a page fewer than before
${PYTHON:-python3} tools/shrink.py "pictures/$p"/*.png
echo "$p: $pages pages"
