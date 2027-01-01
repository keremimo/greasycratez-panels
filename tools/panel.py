#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
"""Writes a panel's screen.json from its effect's own parameter list, or checks it against the panel.

    panel.py json  NAME PARAMS_TSV VERSION       prints screen.json
    panel.py check NAME PARAMS_TSV DESCRIBE_TSV  every parameter shown exactly once, choices with the right count

PARAMS_TSV is tools/params.cpp's output, DESCRIBE_TSV tools/describe.cpp's. A parameter left off the panel on purpose is
in panels/NAME/left-out.txt: "name: reason"; the name may be a pattern ("Curve *").
"from N: reason" leaves out every parameter from index N on: the panel's screen.json does not list them.
"#A-B: reason" (or "#A") leaves out the parameters A to B, and screen.json does not list them either: the panel's handles are
then the places of the ones that are listed (the host takes 512 at most, and draws again when a listed one moves).
"""
import json, sys
from fnmatch import fnmatch
from pathlib import Path

mode, name, params_file = sys.argv[1:4]
root = Path(__file__).resolve().parent.parent
params = [line.split('\t') for line in Path(params_file).read_text().splitlines()]
plugin = json.loads((root / 'build/upstream' / name / 'plugin.json').read_text())

# A plug-in may name its parameters after a setting (Doublez, its algorithm). names.txt has those it starts with, which the
# host compares: "index: name".
named = root / 'panels' / name / 'names.txt'
if named.exists():
    for line in named.read_text().splitlines():
        i, _, title = line.partition(': ')
        params[int(i)][0] = title

left = root / 'panels' / name / 'left-out.txt'
skipped = {l.split(':')[0].strip() for l in left.read_text().splitlines() if l.strip()} if left.exists() else set()
for s in skipped:
    if s.startswith('from '): params = params[:int(s[5:])]
unlisted = set()
for s in skipped:
    if s.startswith('#'):
        a, _, b = s[1:].partition(' ')[0].partition('-')
        unlisted |= set(range(int(a), int(b or a) + 1))
listed = [(i, *p) for i, p in enumerate(params) if i not in unlisted] # a handle is a place in this list
if len(listed) > 512: sys.exit(f'{name}: {len(listed)} parameters listed, 512 at most')

if mode == 'json':
    lines = []
    for i, title, steps in listed:
        entry = {'index': i, 'name': title}
        if int(steps): entry['steps'] = int(steps)
        elif name == 'MoodRing': entry['steps'] = 127 # its knobs are 0 to 127, which its parameter list does not say
        lines.append('    ' + json.dumps(entry))
    by_greasy = 'By GreasyCratez' in (root / 'panels' / name / 'panel.cpp').read_text()[:400]
    head = {'name': f'{name} Panel', 'author': 'GreasyCratez; panel kit by Kerem Kilic (Ellic Studio)' if by_greasy else f'Kerem Kilic (Ellic Studio); {name} and its look by GreasyCratez',
            'version': sys.argv[4], 'sdk': 1, 'library': 'screen-aarch64.so',
            'plugin': {'vst2': plugin['uid'], 'name': plugin['name'], 'vendor': plugin['manufacturer']}}
    print(json.dumps(head, indent=2)[:-2] + ',\n  "params": [\n' + ',\n'.join(lines) + '\n  ]\n}')
else:
    params = [(t, s) for _, t, s in listed]
    skipped = {t for t, _ in params if any(fnmatch(t, s) for s in skipped)}
    places, bad = {}, []
    for line in Path(sys.argv[4]).read_text().splitlines():
        handle, page, label, *count = line.split('\t')
        handle = int(handle)
        if handle == -2:
            if int(page) != len(params): bad.append(f'its Spec says {page} parameters, screen.json lists {len(params)}')
            continue
        if handle < 0: bad.append(f'{page}: {count[0]} px high, 220 at most'); continue
        if handle >= len(params): bad.append(f'{page} {label}: no parameter {handle}'); continue
        if label != 'Push': places.setdefault(handle, []).append(f'{page} {label}')
        if count and int(params[handle][1]) != int(count[0]) - 1: bad.append(f'{page} {label}: {count[0]} words, the plug-in has {int(params[handle][1]) + 1}')
    for i, (title, _) in enumerate(params):
        at = places.get(i, [])
        if title in skipped and at: bad.append(f'{title}: in left-out.txt and on {at[0]}')
        elif not at and title not in skipped: bad.append(f'{title}: not on the panel')
        elif len(at) > 1: bad.append(f'{title}: twice, {" and ".join(at)}')
        elif at: print(f'  {i:3} {title:16} {at[0]}')
    for b in bad: print(f'{name}: {b}', file=sys.stderr)
    sys.exit(bool(bad))
