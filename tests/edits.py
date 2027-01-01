#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
"""Turns K1-K3 on every row of every page of a panel, in the SDK's host on the real effect, and checks that every
parameter on a row gets a pot, that the knobs end where the pot put them, and that the panel is never stopped.

    edits.py NAME      (after make pictures)
"""
import json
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
listed = [p['index'] for p in json.loads((root / 'panels' / name / 'screen.json').read_text())['params']] # by handle
expect = set()
for line in (work / 'describe.tsv').read_text().splitlines():
    handle, page, label = line.split('\t')[:3]
    if int(handle) >= 0 and side_of[page] != 'Dips' and label != 'Push' and not re.match(r'(Step|Line|Key) \d+$|Files$', label):
        expect.add(int(handle))


def play(only=None, pots=(1, 2, 3)):
    """One run: the rows in `only` ((page, row) pairs), or every row, with the pots in `pots`. Returns the output, the controls that had a pot, the values at the end."""
    steps = []
    for i, (page, side, count) in enumerate(pages):
        if i:
            steps.append('plus')
        if side == 'Dips':
            if only is None:
                steps += ['push', 'wheel:15', 'push']
            continue
        steps.append('wheel:-9')
        for r in range(int(count)):
            if only is None or (page, r) in only:
                steps += [f'k{k}:{to}' for to in (20, 100) for k in pots]
            if r + 1 < int(count):
                steps.append('wheel:1')
    run = subprocess.run([root / 'sdk/build/sample-preview', work / 'effect.so', work / 'edits', '--companion', work / 'package', *steps],
                         capture_output=True, text=True)
    out = run.stdout + run.stderr
    if run.returncode or 'stopped=' in out:
        print(name, 'failed:', [l for l in out.splitlines() if 'stopped' in l] or out[-300:])
        sys.exit(1)
    return ({listed.index(int(i)) for line in re.findall(r'^controls=(.*)$', out, re.M) for i in line.split(',') if int(i) >= 0}, # the host says the plug-in's own numbers
            {listed.index(int(i)): float(v) for i, v in re.findall(r'^param=(\d+):([\d.]+)', out, re.M)})


(work / 'edits').mkdir(exist_ok=True)
turned, value = play()
plain = (work / 'params.tsv').read_text().splitlines()
knobs = [h for h, i in enumerate(listed) if plain[i].endswith('\t0')]
missed = expect - turned


def off(value):
    return {i for i in expect if i in knobs and abs(value.get(i, -1) - 100 / 127) > 0.002}


# Some effects move their own knobs: a preset that loads, a switch that starts a ramp. A knob that did not end where its
# pot put it gets a run with its own row alone, and if its neighbour there moves it (a memory, a morph), with its pot alone.
wrong = off(value)
alone = set()
for page, side, count in pages:
    if not wrong or side == 'Dips':
        continue
    for r in range(int(count)):
        for pots in ((1, 2, 3), (1,), (2,), (3,)):
            if not wrong:
                break
            turned_now, value = play({(page, r)}, pots)
            if not wrong & turned_now:
                break
            left = wrong & off(value)
            alone |= wrong - left
            wrong = left
if missed or wrong:
    print(name, 'failed: never on a pot:', sorted(missed), 'not where its pot put it:', sorted(wrong))
    sys.exit(1)
print(f'{name}: {len(expect)} parameters on rows, each reached by a pot; {len(expect & set(knobs))} knobs read back where the pot put them'
      + (f' ({len(alone)} in a run of their own: the plug-in moves them)' if alone else ''))
