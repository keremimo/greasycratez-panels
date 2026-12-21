#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
"""Writes a panel's screen.json from its effect's own parameter list, or checks it against the panel.

    panel.py json  NAME PARAMS_TSV VERSION       prints screen.json
    panel.py check NAME PARAMS_TSV DESCRIBE_TSV  every parameter shown exactly once, choices with the right count

PARAMS_TSV is tools/params.cpp's output, DESCRIBE_TSV tools/describe.cpp's. A parameter left off the panel on purpose is
in panels/NAME/left-out.txt: "name: reason"; the name may be a pattern ("Curve *").
"from N: reason" leaves out every parameter from index N on: the panel's screen.json does not list them.
"""
import json, sys
from fnmatch import fnmatch
from pathlib import Path

mode, name, params_file = sys.argv[1:4]
root = Path(__file__).resolve().parent.parent
params = [line.split('\t') for line in Path(params_file).read_text().splitlines()]
plugin = json.loads((root / 'build/upstream' / name / 'plugin.json').read_text())

left = root / 'panels' / name / 'left-out.txt'
skipped = {l.split(':')[0].strip() for l in left.read_text().splitlines() if l.strip()} if left.exists() else set()
for s in skipped:
    if s.startswith('from '): params = params[:int(s[5:])]

if mode == 'json':
    lines = []
    for i, (title, steps) in enumerate(params):
        entry = {'index': i, 'name': title}
        if int(steps): entry['steps'] = int(steps)
        elif name == 'MoodRing': entry['steps'] = 127 # its knobs are 0 to 127, which its parameter list does not say
        lines.append('    ' + json.dumps(entry))
    head = {'name': f'{name} Panel', 'author': f'Kerem Kilic (Ellic Studio); {name} and its look by GreasyCratez',
            'version': sys.argv[4], 'sdk': 1, 'library': 'screen-aarch64.so',
            'plugin': {'vst2': plugin['uid'], 'name': plugin['name'], 'vendor': plugin['manufacturer']}}
    print(json.dumps(head, indent=2)[:-2] + ',\n  "params": [\n' + ',\n'.join(lines) + '\n  ]\n}')
else:
    skipped = {t for t, _ in params if any(fnmatch(t, s) for s in skipped)}
    places, bad = {}, []
    for line in Path(sys.argv[4]).read_text().splitlines():
        handle, page, label, *count = line.split('\t')
        handle = int(handle)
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
