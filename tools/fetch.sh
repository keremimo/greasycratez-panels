#!/bin/sh
# SPDX-License-Identifier: MIT
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
# Gets inMusic's plug-in SDK and the effects in effects.txt at their release tags, into build/upstream. Reference only:
# nothing of them is built into a panel.
set -e
cd "$(dirname "$0")/.."
mkdir -p build/upstream
get() { # folder, repository, tag (empty: the default branch)
    d="build/upstream/$1"
    if [ -d "$d" ] && [ "$(cat "$d/.tag" 2>/dev/null)" = "$3" ]; then return; fi
    rm -rf "$d"
    git clone -q -c advice.detachedHead=false --depth 1 ${3:+--branch "$3"} "https://github.com/$2.git" "$d"
    printf '%s\n' "$3" > "$d/.tag"
    echo "$1 $3"
}
get mpc-sdk inmusic-software/mpc-plugin-builder-sdk ""
grep -v '^#' effects.txt | while read -r name repo tag; do [ -z "$name" ] || get "$name" "$repo" "$tag"; done
