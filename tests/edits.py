#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
"""Turns K1-K3 on every row of every page of a panel, in the SDK's host on the real effect, and checks that every
parameter on a row gets a pot, that the knobs end where the pot put them, and that the panel is never stopped.

    edits.py NAME      (after make pictures)
"""
import re
import subprocess
import sys
from pathlib import Path

name = sys.argv[1]
root = Path(__file__).resolve().parent.parent
work = root / 'build' / name
source = (root / 'panels' / name / 'panel.cpp').read_text()
pages = re.findall(r'^    \{"([^"]+)", Side::(\w+), (\d),', source, re.M)
side_of = {page: side for page, side, _ in pages}
expect = set()
for line in (work / 'describe.tsv').read_text().splitlines():
    handle, page, label = line.split('\t')[:3]
    if side_of[page] != 'Dips' and label != 'Push':
        expect.add(int(handle))
steps = []
for i, (page, side, count) in enumerate(pages):
    if i:
        steps.append('plus')
    if side == 'Dips':
        steps += ['push', 'wheel:15', 'push']
        continue
    steps.append('wheel:-9')
    for r in range(int(count)):
        steps += ['k1:20', 'k2:20', 'k3:20', 'k1:100', 'k2:100', 'k3:100']
        if r + 1 < int(count):
            steps.append('wheel:1')
(work / 'edits').mkdir(exist_ok=True)
run = subprocess.run([root / 'sdk/build/sample-preview', work / 'effect.so', work / 'edits', '--companion', work / 'package', *steps],
                     capture_output=True, text=True)
out = run.stdout + run.stderr
turned = {int(h) for line in re.findall(r'^controls=(.*)$', out, re.M) for h in line.split(',')}
value = {int(i): float(v) for i, v in re.findall(r'^param=(\d+):([\d.]+)', out, re.M)}
knobs = [i for i, line in enumerate((work / 'params.tsv').read_text().splitlines()) if line.endswith('\t0')]
missed = expect - turned
wrong = [i for i in expect if i in knobs and abs(value.get(i, -1) - 100 / 127) > 0.002]
if run.returncode or 'stopped=' in out or missed or wrong:
    print(name, 'failed:', [l for l in out.splitlines() if 'stopped' in l], 'never on a pot:', sorted(missed), 'not where its pot put it:', wrong)
    sys.exit(1)
print(f'{name}: {len(expect)} parameters on rows, each reached by a pot; {len(expect & set(knobs))} knobs read back where the pot put them')
