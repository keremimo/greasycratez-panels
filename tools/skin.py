#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
"""Reads a plug-in's own MPC skin out of its release zip (build/zips/NAME.zip, tools/zips.sh): its tabs, what is on each,
which parameters can be touched there and which are only shown, and a tab's picture."""
import io, json, re, zipfile
from functools import cached_property
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TOUCH = {'Q-Link', 'Show Overlay', 'Toggle Switch', 'Button', 'Slider', 'KnobOverlay', 'MenuOverlay', 'XYPad', 'Focus'}


class Skin:
    def __init__(self, name):
        self.name = name
        self.zip = zipfile.ZipFile(ROOT / 'build/zips' / f'{name}.zip')
        self.files = {n.split('/')[-1]: n for n in self.zip.namelist()}
        page = json.loads(self.zip.read(self.files['TUI.json']))['pageData']
        self.parts = {d['key']: d['value'] for d in page['componentDefinitions']['localComponentDefinitions']}
        self.raw = page['tabs']
        self._does = {}

    def does(self, kind):
        """What a component of this kind can do: its actions' handlers and the kinds of part in it."""
        if kind not in self.parts: return {kind}
        if kind not in self._does:
            self._does[kind] = set() # a part inside itself ends here
            part = self.parts[kind]
            found = {a['handler'] for a in part.get('actions', [])}
            for c in part.get('componentsData', []): found |= self.does(c['componentData']['type'])
            self._does[kind] = found
        return self._does[kind]

    @staticmethod
    def params(component):
        named = [m['value'] for m in component.get('handle remapping', {}).get('map', [])]
        data = component['componentData'].get('data')
        if isinstance(data, dict): named += [v for v in data.values() if isinstance(v, str)]
        return list(dict.fromkeys(int(m[1]) for v in named if (m := re.fullmatch(r'Parameter (\d+)', str(v)))))

    def walk(self, part, x=0, y=0, deep=0):
        for c in part.get('componentsData', []):
            try: bx, by, w, h = map(float, c['bounds']['bounds'].split()[:4])
            except ValueError: continue
            d, params = c['componentData'], self.params(c)
            yield d, params, (x + bx, y + by, w, h)
            if not params and d['type'] in self.parts and deep < 4: yield from self.walk(self.parts[d['type']], x + bx, y + by, deep + 1)

    @cached_property
    def tabs(self):
        """[(name, [(parameter, can it be touched, box)])] in the skin's own order."""
        return [(t['tabName'], [(p, bool(self.does(d['type']) & TOUCH), box) for d, params, box in self.walk(t['componentDefinition']) for p in params])
                for t in self.raw]

    @cached_property
    def touched(self):
        """parameter: whether any tab lets you touch it. One that is not here is on no tab."""
        out = {}
        for _, items in self.tabs:
            for p, live, _ in items: out[p] = out.get(p, False) or live
        return out

    def picture(self, tab):
        """A tab without its moving parts: the background and the still images on it."""
        from PIL import Image
        part = self.raw[tab]['componentDefinition']
        back = part['backgroundData']['unfocussed']
        colour = back['colour'][-6:] or '000000'
        out = Image.new('RGB', (1280, 628), '#' + colour)
        def put(name, x, y, w=None, h=None):
            if name not in self.files: return
            im = Image.open(io.BytesIO(self.zip.read(self.files[name]))).convert('RGBA')
            if w and h and im.size != (round(w), round(h)) and im.size[1] < 2000: im = im.resize((max(1, round(w)), max(1, round(h))))
            out.paste(im, (round(x), round(y)), im)
        put(back['image'], 0, 0)
        for d, params, (x, y, w, h) in self.walk(part):
            if d['type'] == 'Image' and not params: put(d['data'].get('image', ''), x, y, w, h)
        return out
