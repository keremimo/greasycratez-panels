#!/bin/sh
# SPDX-License-Identifier: MIT
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
# Gets inMusic's plug-in SDK and the plug-ins in effects.txt at their release tags, into build/upstream. Reference only:
# nothing of them is built into a panel. Only their code, manifests and skin scripts: the rest is pictures, ten times as big.
set -e
cd "$(dirname "$0")/.."
mkdir -p build/upstream
if [ "$1" = one ]; then # folder, repository, tag (empty: the default branch)
    d="build/upstream/$2"
    if [ -d "$d" ] && [ "$(cat "$d/.tag" 2>/dev/null)" = "$4" ]; then exit; fi
    rm -rf "$d"
    git clone -q --filter=blob:none --no-checkout --depth 1 ${4:+--branch "$4"} "https://github.com/$3.git" "$d" 2>/dev/null
    [ "$2" = mpc-sdk ] || git -C "$d" sparse-checkout set --no-cone '/*' '!/docs/' '/docs/DESIGN.md' '!/tools/' '/tools/*.py' '!/browser_images/'
    git -C "$d" -c advice.detachedHead=false checkout -q
    printf '%s\n' "$4" > "$d/.tag"
    echo "$2 $4"
    exit
fi
sh "$0" one mpc-sdk inmusic-software/mpc-plugin-builder-sdk ""
grep -v '^#' effects.txt | grep . | xargs -P 12 -L 1 sh tools/fetch.sh one
