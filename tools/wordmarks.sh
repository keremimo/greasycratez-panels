#!/bin/sh
# SPDX-License-Identifier: MIT
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
# panels/<Effect>/wordmark.h for every line of panels/wordmarks.txt: Effect:font file in kit/fonts[@weight]:size:spacing:letters
set -e
while IFS=: read -r effect font size spacing letters; do
  "${PYTHON:-python3}" kit/fonts.py "panels/$effect/wordmark.h" "wordmark:kit/fonts/$font:$size:$spacing:$letters"
done < panels/wordmarks.txt
