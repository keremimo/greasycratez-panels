#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
"""Brings README.md's two tables up to date: python3 tools/readme.py [DESCRIPTIONS_JSON]

The descriptions and the Push column of a row already there are kept. A plug-in of effects.txt without a row gets one; its
description comes from DESCRIPTIONS_JSON ({"Name": "text"}), its pages, version and Push from the panel. Needs
build/NAME/describe.tsv and words.tsv (make check)."""
import json, re, sys
from pathlib import Path

root = Path(__file__).resolve().parent.parent
readme = root / 'README.md'
text = readme.read_text()
given = json.loads(Path(sys.argv[1]).read_text()) if len(sys.argv) > 1 else {}
rows = {m[1]: (m[2], m[3]) for m in re.finditer(r'^\| \[([^\]]+)\]\([^)]*\), (.+?) \| [^|]* \| [^|]* \| (.+?) \|$', text, re.M)}

def pages(name):
    source = (root / 'panels' / name / 'panel.cpp').read_text()
    tabs = re.findall(r'^ *\{"([^"]+)", Side::', source, re.M)
    return ', '.join(tabs) if len(tabs) <= 10 else f'{len(tabs)} pages, {tabs[0]} to {tabs[-1]}'
def push(name):
    source = (root / 'panels' / name / 'panel.cpp').read_text()
    handle = int(re.search(r'Spec panel \{&theme, \w+, [^,]*, \d+, (-?\d+)', source)[1])
    names = [p['name'] for p in json.loads((root / 'panels' / name / 'screen.json').read_text())['params']]
    return names[handle] if handle >= 0 else "The row's switch"
tables = {'effect': [], 'instrument': []}
for line in (root / 'effects.txt').read_text().splitlines():
    if not line.strip() or line.startswith('#'): continue
    name, repo, tag = line.split()[:3]
    kind = json.loads((root / 'build/upstream' / name / 'plugin.json').read_text())['kind']
    about, key = rows.get(name) or (given[name], push(name))
    own = ' †' if 'By GreasyCratez' in (root / 'panels' / name / 'panel.cpp').read_text()[:400] else ''
    version = re.sub(r'^.*v(?=\d)', '', tag)
    tables[kind].append(f'| [{name}](https://github.com/{repo}), {about} | {version}{own} | {pages(name)} | {key} |')
for kind, lines in tables.items():
    a, b = f'<!-- {kind}s -->\n', f'<!-- end of {kind}s -->\n'
    head = f'| {kind.capitalize()} | Made for | Pages | Push |\n|---|---|---|---|\n'
    text = text[:text.index(a) + len(a)] + head + '\n'.join(sorted(lines, key=str.lower)) + '\n' + text[text.index(b):]
    print(f'{kind}s: {len(lines)}')
readme.write_text(text)
