#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
"""Writes panels from the plug-ins' own skins: panels/NAME/panel.cpp, art.h and left-out.txt.

    make_panels.py NAME ...       (none: every one in tools/specs.py)

The pages are the skin's tabs, their controls in the skin's order, nine to a page. What the skin only shows (lamps,
meters, lines of text) is left out. tools/specs.py says what differs for a plug-in: its picture, colours, names, pages.
Needs Pillow, `make build/NAME/params.tsv` and tools/zips.sh NAME. The panels are checked in: this runs when one changes.
"""
import re, sys
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
from PIL import Image
sys.path.insert(0, str(Path(__file__).parent))
from skin import Skin
from specs import SPECS

ROOT = Path(__file__).resolve().parent.parent
SIGNS = ''.join(chr(c) for c in range(35, 127) if c not in (63, 92)) # one a pixel: 90 colours, no escapes, no trigraphs

# --- Colours: (r, g, b) ---

def parse(h): return tuple(int(h[i:i + 2], 16) for i in (0, 2, 4))
def mix(a, b, t): return tuple(round(x * (1 - t) + y * t) for x, y in zip(a, b))
def light(c): return sum(w * (v / 12.92 if v <= .03928 else ((v + .055) / 1.055) ** 2.4) for w, v in zip((.2126, .7152, .0722), (x / 255 for x in c)))
def contrast(a, b): a, b = sorted((light(a), light(b))); return (b + .05) / (a + .05)
def vivid(c): return max(c) - min(c)
WHITE, BLACK = (255, 255, 255), (16, 16, 18)
def best(*on): return max((WHITE, BLACK), key=lambda t: min(contrast(t, c) for c in on))
def cpp(c): return 'rgb(%d, %d, %d)' % c

def ink(base, pick):
    """A page's colours: a little lighter above and darker below `base`, text that reads on both, `pick` for what is lit."""
    hi, lo = mix(base, WHITE, .07), mix(base, (0, 0, 0), .22)
    text = best(hi, lo)
    for step in range(12): # a base in the middle greys: no text reads on both ends, so they move apart from it
        if min(contrast(text, hi), contrast(text, lo)) >= 5.2: break
        away = (0, 0, 0) if text == WHITE else WHITE
        hi, lo = mix(hi, away, .09), mix(lo, away, .09)
    soft = next((s for t in (.3, .22, .14, .07) if min(contrast(s := mix(text, mix(hi, lo, .5), t), hi), contrast(s, lo)) >= 4.5), text)
    for step in range(12): # what is lit must stand out from the page
        if min(contrast(pick, hi), contrast(pick, lo)) >= 2.4: break
        pick = mix(pick, text, .14)
    return hi, lo, text, soft, pick, best(pick)

def clusters(im, box):
    im = im.crop(box).resize((160, 100)).quantize(12, Image.Quantize.MAXCOVERAGE, kmeans=3)
    pal = im.getpalette()
    return sorted(((n, tuple(pal[i * 3:i * 3 + 3])) for n, i in im.getcolors()), reverse=True)

def colours(skin, effect, spec):
    """The skin's own: the panel's largest colour, and the most vivid one on it."""
    im = skin.picture(0)
    found = clusters(im, (70, 90, 620, 560) if effect else (90, 80, 1190, 600))
    base = parse(spec['face']) if 'face' in spec else found[0][1]
    lit = [c for n, c in found[1:] if n > 60] + [c for n, c in clusters(im, (60, 20, 1220, 600)) if n > 60]
    pick = parse(spec['pick']) if 'pick' in spec else max(lit, key=lambda c: vivid(c) * min(contrast(c, base), 4), default=WHITE)
    if 'pick' not in spec and vivid(pick) < 50: pick = best(base)
    dark = parse(spec['dark']) if 'dark' in spec else (clusters(im, (680, 90, 1210, 560))[0][1] if effect else base)
    return base, dark, pick

CAPS = {'black': ('Ridged', '5a5a5e', '333336', '101012', 'ffffff', '000000'), 'silver': ('Grooved', 'f0f0f0', 'b4b4b8', '606066', '202024', '000000'),
        'cream': ('Smooth', 'fff8e4', 'eadfc0', 'a89c7c', '3a2a20', '5a4a40'), 'white': ('Smooth', 'ffffff', 'e6e2dc', 'a8a29a', '303034', '6a6660'),
        'gold': ('Dotted', 'f0d890', 'b8903c', '5c4214', '201404', 'd8b45c')}

def cap_of(spec, base):
    cap = spec.get('cap', 'black' if light(base) > .03 else 'silver')
    if cap in CAPS: kind, *c = CAPS[cap]; return kind, [parse(x) for x in c]
    c = parse(cap) # a colour: a smooth cap of it
    return 'Smooth', [mix(c, WHITE, .35), c, mix(c, (0, 0, 0), .55), best(c), mix(c, (0, 0, 0), .7)]

# --- A picture as text ---

def photo(im, name):
    im = im.quantize(len(SIGNS), Image.Quantize.MEDIANCUT, kmeans=2, dither=Image.Dither.FLOYDSTEINBERG)
    pal = (im.getpalette() + [0] * 270)[:270]
    w, h = im.size
    data = im.tobytes()
    rows = ['"' + ''.join(SIGNS[i] for i in data[y * w:y * w + w]) + '"' for y in range(h)]
    return (f'static constexpr unsigned char {name}_colours[] {{{",".join(map(str, pal))}}};\n'
            f'static constexpr kit::Photo {name} {{{w}, {h}, {name}_colours,\n' + '\n'.join(rows) + '};\n')

def banner(skin, spec, high):
    tab, box = spec['art'] if len(spec.get('art', ())) == 2 else (0, (26, 8, 26 + max(320, 124 + 36 * len(skin.name)), 62)) # the title strip, as far as the name goes
    if len(spec.get('art', (0, 0))) == 4: tab, box = 0, spec['art']
    im = skin.picture(tab).crop(box)
    w, h = im.size
    k = min(320 / w, high / h)
    return im.resize((max(8, round(w * k)), max(8, round(h * k))), Image.Resampling.LANCZOS)

# --- Controls ---

def plain(s): # the kit's letters are ASCII
    for a, b in {'♯': '#', '♭': 'b', '→': '>', '←': '<', '–': '-', '—': '-', '°': '', '×': 'x', '½': '1/2', '¼': '1/4', '²': '2', 'µ': 'u', '±': '+/-', '·': '.', '’': "'"}.items(): s = s.replace(a, b)
    return s.encode('ascii', 'ignore').decode().strip().replace('\\', '/').replace('"', "'")

class Param:
    def __init__(self, i, line):
        self.i = i
        self.name, steps, self.kind, self.default, words, blank = (line.split('\t') + [''] * 6)[:6]
        self.blank = bool(blank)
        self.steps, self.words = int(steps), [plain(w) for w in words.split('|')] if words else []
    def control(self, h, label):
        label = plain(label).upper()
        w = self.words
        if self.kind == 'B' or [x.lower() for x in w] == ['off', 'on']: return f'toggle({h}, "{label}")'
        if self.kind == 'C' and len(w) in (2, 3) and all(w) and sum(map(len, w)) <= (13 if len(w) == 3 else 16):
            return f'choice({h}, "{label}", ' + ', '.join(f'"{x}"' for x in w) + ')'
        if self.kind == 'C' or (self.kind == 'I' and self.steps < 24): return f'list({h}, "{label}")'
        return f'knob({h}, "{label}")'
    @property
    def switch(self): return self.kind == 'B' or [x.lower() for x in self.words] == ['off', 'on']

STAGES = ('attack', 'decay', 'sustain', 'release')
SHORT = {'Attack': 'Atk', 'Release': 'Rel', 'Resonance': 'Reso', 'Feedback': 'Fdbk', 'Velocity': 'Vel', 'Envelope': 'Env', 'Filter': 'Flt', 'Frequency': 'Freq',
         'Reverb': 'Rev', 'Amount': 'Amt', 'Release': 'Rel', 'Sustain': 'Sus', 'Sequencer': 'Seq', 'Transpose': 'Transp', 'Pressure': 'Press'}

LABELS = {'Files Load': 'Load', 'Browse Clear': 'Clear'}

def trimmed(names):
    """The names without the word they all start with ("Osc1 Wave", "Osc1 Tune"), and that word."""
    first = Counter(n.split(' ')[0] for n in names if ' ' in n)
    if len(names) >= 3 and first and (top := first.most_common(1)[0])[1] == len(names) and len({n.split(' ', 1)[1] for n in names}) == len(names):
        return [n.split(' ', 1)[1] for n in names], top[0]
    return names, ''

def fitted(name): # about 96 pixels of the label font
    if len(name) > 13:
        for a, b in SHORT.items():
            if len(name) > 13: name = name.replace(a, b)
    return name

def stem(n): return re.sub(r'\d+', '#', n)

def browser(ps):
    """The plug-in's own file list, as kit::Files wants it: (line, key, count, path, up, back, on, load, middle), or None."""
    at, seen = {}, Counter()
    for p in ps: # a name used for several lines: numbered
        seen[p.name] += 1
        at.setdefault(p.name, p.i); at.setdefault(f'{p.name} {seen[p.name]}', p.i)
    def first(*names): return next((at[n] for n in names if n in at), -1)
    for line, key, count in (('File Name {}', 'File Row {}', 8), ('Browser Text {}', 'Browser Row {}', 8), ('Browse Line {}', 'Browse Pick {}', 7),
                             ('Browse Line {}', 'Browse Line Key {}', 7), ('File {}', 'Line {}', 7),
                             ('Row Name {}', 'Photo Row {}', 8), ('Line {}', 'Pick {}', 7), ('Text line{}', 'Line {}', 5), ('List {}', 'Line {}', 5)):
        lines, keys = [[at.get(s.format(k + 1), -9) for k in range(count)] for s in (line, key)]
        if min(lines + keys) < 0: continue
        assert lines == list(range(lines[0], lines[0] + count)) and keys == list(range(keys[0], keys[0] + count)), (lines, keys)
        own = 'Browse Up' in at or count == 5 or key == 'Pick {}' # these keep the middle line in hand
        return (lines[0], keys[0], count, first('Files Path', 'Browser Folder', 'Browse Path', 'Folder Name', 'Text path', 'Path', 'Folder'),
                first('Files Up', 'Browser Up', 'Browse Back', 'Folder Back', 'Folder Up', 'Back'), first('Files Prev', 'Browser Page Back', 'Browse Up', 'Page Up', 'List Back', 'Up'),
                first('Files Next', 'Browser Page On', 'Browse Down', 'Page Down', 'List More', 'Down'), first('Browse Open', 'Browse Load', 'Load') if own else -1, count // 2 if own else -1)
    return None

# --- Pages ---

class Page:
    def __init__(self, tab, side='Dark'):
        self.tab, self.side, self.rows, self.heights, self.extra, self.need = tab, side, [], [], '', []
        self.high = 0 # a banner's height
        self.labels = {}

def rows_of(cells):
    cells = cells + [None] * (-len(cells) % 3)
    return [cells[i:i + 3] for i in range(0, len(cells), 3)]

def high(row):
    return 46 if all(p is None or p.switch for p in row) else 66

def chunks(ps, most):
    """Pages of at most `most` controls, the rows shared out evenly: no page with one control alone after a full one."""
    rows = [ps[i:i + 3] for i in range(0, len(ps), 3)]
    pages = -(-len(rows) // (most // 3))
    out = []
    for k in range(pages):
        a, b = (-(-len(rows) * j // pages) for j in (k, k + 1))
        out.append([p for r in rows[a:b] for p in r])
    return out

def next_name(tab, k):
    if not k: return tab
    return tab + chr(65 + k) if tab[-1:].isdigit() else f'{tab} {k + 1}'

def sources(ps):
    """A patch bay's switches by where they come from: [(source, [(switch, target)])], or None. "Follow > Decay", "Pin SEQ->LPG"."""
    pairs = [re.fullmatch(r'(?:Pin )?(.+?) ?-?> ?(.+)', p.name) for p in ps]
    if len(ps) < 12 or not all(pairs): return None
    out = {}
    for p, m in zip(ps, pairs): out.setdefault(m[1], []).append((p, m[2]))
    return list(out.items()) if max(map(len, out.values())) >= 3 else None

def lay_out(tab, ps, most, side='Dark'):
    """A tab's controls as pages: an envelope's four stages get a page with its shape, rows of switches a grid, the rest nine a page."""
    pages, rest, i = [], [], 0
    def flush():
        nonlocal rest
        flat = len(rest) >= 24 and all(q.switch or q.kind == 'C' or (q.kind == 'I' and q.steps < 24) for q in rest) # lists and switches read in less height than knobs
        for c in chunks(rest, 12 if flat and side != 'Board' else most):
            p = Page(tab, side)
            p.rows = rows_of(c)
            # eight or more in a numbered row: bars over them
            runs = [c[0].i]
            if side != 'Board' and len(c) >= 6 and len({stem(q.name) for q in c}) == 1 and all(not q.switch and q.kind != 'C' for q in c) and [q.i for q in c] == list(range(c[0].i, c[0].i + len(c))):
                p.extra = ('bars', c[0].i, len(c)); p.high = 44
            pages.append(p)
        rest = []
    while i < len(ps):
        run = i
        while run < len(ps) and ps[run].switch and '>' in ps[run].name: run += 1
        if side != 'Board' and (bay := sources(ps[i:run])):
            flush()
            for source, cells in bay:
                for c in chunks(cells, 9):
                    p = Page(source.upper(), side)
                    p.rows, p.labels = rows_of([q for q, _ in c]), {q.i: fitted(target) for q, target in c}
                    pages.append(p)
            i = run
            continue
        run = i # a row of numbered knobs: pages of their own, with their bars
        while run < len(ps) and not ps[run].switch and ps[run].kind != 'C' and stem(ps[run].name) == stem(ps[i].name) and ps[run].i == ps[i].i + run - i: run += 1
        if side != 'Board' and run - i >= 8 and len(rest) != 0 and ps[i].name != stem(ps[i].name):
            flush()
        if side != 'Board' and run - i >= 8 and ps[i].name != stem(ps[i].name):
            rest = ps[i:run]
            flush()
            i = run
            continue
        four = ps[i:i + 4]
        ends = [q.name.lower().split(' ')[-1] for q in four]
        heads = {' '.join(q.name.split(' ')[:-1]) for q in four}
        if side != 'Board' and tuple(ends) == STAGES and len(heads) == 1 and all(q.kind != 'B' for q in four):
            more = []
            head = heads.pop()
            while i + 4 + len(more) < len(ps) and len(more) < 2 and not ps[i + 4 + len(more)].switch and (not head or ps[i + 4 + len(more)].name.startswith(head)): more.append(ps[i + 4 + len(more)])
            flush()
            p = Page(tab, side)
            p.rows = rows_of(four + more)
            p.extra, p.high = ('env', [q.i for q in four]), 64
            pages.append(p)
            i += 4 + len(more)
            continue
        run = i
        while run < len(ps) and ps[run].switch and stem(ps[run].name) == stem(ps[i].name): run += 1
        if side != 'Board' and run - i >= 8:
            flush()
            for a in range(i, run, 32):
                p = Page(tab, 'Steps')
                p.extra = ('steps', [q.i for q in ps[a:min(run, a + 32)]])
                p.high = 200
                pages.append(p)
            i = run
            continue
        rest.append(ps[i])
        i += 1
    flush()
    return pages

def build(name):
    spec = SPECS.get(name, {})
    ps = [Param(i, l) for i, l in enumerate((ROOT / 'build' / name / 'words.tsv').read_text().splitlines())]
    import json
    effect = json.loads((ROOT / 'build/upstream' / name / 'plugin.json').read_text())['kind'] == 'effect'
    skin = Skin(name)
    by_name = {}
    for p in ps: by_name.setdefault(p.name, p)
    def pick(pattern): # names with * and ?, or #index
        from fnmatch import fnmatchcase
        if isinstance(pattern, int): return [ps[pattern]]
        return [p for p in ps if fnmatchcase(p.name, pattern)]
    out_by_hand = {}
    for pattern, why in spec.get('out', {}).items():
        for p in pick(pattern): out_by_hand[p.i] = why
    for p in ps:
        if p.blank: out_by_hand.setdefault(p.i, 'where a finger is on a touch plate: the plug-in has no value to show for it')
    files = browser(ps) if spec.get('files', True) else None
    file_params = set()
    if files:
        line, key, count, *single, middle = files
        file_params = set(range(line, line + count)) | set(range(key, key + count)) | {x for x in single if x >= 0}
    shown, tabs = set(file_params), []
    rename = spec.get('tabs', {})
    if 'pages' in spec: # by hand: [(tab, [name patterns])]; what they leave follows from the skin
        for tab, patterns in spec['pages']:
            got = [p for pat in patterns for p in pick(pat) if p.i not in shown and p.i not in out_by_hand]
            got = list(dict.fromkeys(got)); shown |= {p.i for p in got}
            tabs.append((tab, got))
    for tab, items in skin.tabs:
        got = []
        for i, live, _ in items:
            if i < len(ps) and skin.touched[i] and i not in shown and i not in out_by_hand: shown.add(i); got.append(ps[i])
        tab = plain(rename.get(tab, tab)).upper()
        if got: tabs.append((tab, got))
    # A bank of files on a knob is on no tab of some skins, and it is what loads files without a touch screen.
    banks = [p for p in ps if re.fullmatch(r'(Bank|Bank (Slot|A|B|Gadget|Cover|Room)|Sample Bank|Voice Bank|Syx File|Your File)', p.name) and p.kind == 'I'] if files or spec.get('banks') else []
    for more in spec.get('more', []):
        tab, patterns = more
        got = [p for pat in patterns for p in pick(pat) if p.i not in shown and p.i not in out_by_hand]
        shown |= {p.i for p in got}
        if not got: continue
        home = next((k for k, (t, _) in enumerate(tabs) if t == tab), -1)
        if home >= 0: tabs[home] = (tab, tabs[home][1] + got)
        else: tabs.insert(len(tabs) - (bool(tabs) and tabs[-1][0] == 'BENT'), (tab, got))

    live = len(shown - file_params)
    most = spec.get('most', 9)
    push = next((p.i for p in ps if re.fullmatch(r'(Engage|Engaged|Effect On|Effect|Active|Activate|On|Power|On / Off|Bypass)', p.name) and p.switch), -1) if effect else -1
    if 'push' in spec: push = by_name[spec['push']].i
    main = []
    if not effect: # a page to pick the sound on, with three controls that matter most
        want = spec.get('main') or []
        if not want: # how bright, how wet and how loud, by what such controls are called; then the first knobs there are
            knobs = [p for _, got in tabs for p in got if not p.switch and p.kind in 'FI' and (p.kind == 'F' or p.steps >= 24)]
            for group in ((r'(Filter |LP |VCF |LPF )?(Cutoff|Freq|Frequency)', r'.*Cutoff.*', r'Tone|Bright|Brightness|Morph|Timbre', r'(Filter|VCF|F1|LPF?) ?(1 )?(Freq|Frequency)'),
                          (r'Reverb( Mix| Send| Level)?|Space|Room', r'.*Reverb.*(Mix|Send|Level).*', r'(Filter |LP |VCF )?(Resonance|Reso|Res|Emphasis|Peak)', r'Tone|Bright|Brightness|Morph|Timbre', r'.*(Reson|Reso).*'),
                          (r'(Master )?Volume|Output|Master|Level|Main Volume', r'.*(Volume|Output).*')):
                found = next((p for pat in group for p in knobs if re.fullmatch(pat, p.name) and p.name not in want), None)
                if found: want.append(found.name)
            for p in knobs:
                if len(want) < 3 and p.name not in want: want.insert(len(want) - 1 if len(want) else 0, p.name)
        main = [by_name[n] for n in want[:3]]
        tabs = [(t, [p for p in got if p not in main]) for t, got in tabs]
        shown |= {p.i for p in main}

    pages, photo_at = [], spec.get('high', 78)
    if main:
        p = Page('SOUNDS', 'Face'); p.rows = [main]; p.extra = ('sounds',); p.high = photo_at + 50; p.heights = [72]
        pages.append(p)
    if files:
        mine = [p for p in banks if p.i not in file_params]
        tabs = [(t, [p for p in got if p not in mine]) for t, got in tabs]
        p = Page(spec.get('files_tab', 'FILES'), 'Files')
        beside = [by_name[n] for n in ('Load To', 'Channel', 'File Voice') if n in by_name and by_name[n].i in shown][:1]
        tabs = [(t, [q for q in got if q not in beside]) for t, got in tabs]
        load = [by_name[n] for n in ('Files Load', 'Clear File', 'Browse Clear') if n in by_name and by_name[n].i in shown and by_name[n].i not in file_params][:1]
        tabs = [(t, [q for q in got if q not in load]) for t, got in tabs]
        row = ((mine[:1] or [None]) + (load or [None]) + (mine[1:2] or beside) + [None] * 3)[:3]
        if not any(row[:2]): row = [row[2], None, None]
        shown |= {q.i for q in row if q}
        for q in mine[2:]: shown.add(q.i); tabs.append(('FILES', [q]))
        p.rows, p.extra, p.high, p.heights = [row], ('files', files), 138 if any(row) else 196, [62] if any(row) else [4]
        file_page = p
    first_tab = True
    if effect: tabs = [(t, [p for p in got if p.i != push or k == 0]) for k, (t, got) in enumerate(tabs)] # it is on the pedal
    for tab, got in tabs:
        if not got: continue
        side = 'Board' if tab == 'BENT' else 'Dark'
        some = lay_out(tab, got, most, side)
        if effect and first_tab and some:
            # the pedal: its picture over two rows, its footswitch last
            got = [p for p in got if p.i != push]
            face = got[:5] + [None] * (5 - len(got[:5])) + [ps[push] if push >= 0 else (got[5] if len(got) > 5 else None)]
            p = Page(tab, 'Face'); p.rows = rows_of(face); p.extra = ('photo',); p.high = photo_at; p.heights = [61, 61]
            used = {q.i for q in face if q}
            some = [p] + lay_out(tab, [q for q in got if q.i not in used], most, side)
        first_tab = False
        pages += some
    if files: # after the sounds, or after an effect's pedal
        pages.insert(1, file_page)
    # the last one or two controls of one tab alone on a page join the page before, when that has a place
    k = 1
    while k < len(pages):
        a, b = pages[k - 1], pages[k]
        ca, cb = [[q for r in p.rows for q in r if q] for p in (a, b)]
        shape = a.extra[:1] == ('env',) # three under an envelope still leave all its values on the screen
        if a.tab == b.tab and (not a.extra or (shape and len(cb) <= 3)) and not b.extra and a.side == b.side and len(ca) + len(cb) <= (9 if shape else most): a.rows = rows_of(ca + cb); pages.pop(k); continue
        k += 1
    count, seen = Counter(), Counter()
    for p in pages: p.name = next_name(p.tab, seen[p.tab]); seen[p.tab] += 1

    # handles: the listed parameters in the plug-in's order
    listed = sorted(shown)
    missing = [p for p in ps if p.i not in shown]
    handle = {i: h for h, i in enumerate(listed)}
    base, dark, accent = colours(skin, effect, spec)
    face, back = ink(base, accent), ink(dark, parse(spec['dpick']) if 'dpick' in spec else accent)
    kind, caps = cap_of(spec, base)
    board = parse(spec['board']) if 'board' in spec else mix(dark, (110, 30, 40), .55)
    board_hi, board_lo = mix(board, (0, 0, 0), .25), mix(board, (0, 0, 0), .62)
    led = parse(spec['led']) if 'led' in spec else (accent if vivid(accent) > 90 and light(accent) > .12 else (255, 70, 50))

    lines, statics, k = [], [], 0
    for n, p in enumerate(pages):
        names = [q.name for r in p.rows for q in r if q]
        cut, word = trimmed([x for x in names]) if p.extra[:1] != ('sounds',) else (names, '')
        labels = dict(zip([q.i for r in p.rows for q in r if q], [{**LABELS, **spec.get('labels', {})}.get(x, fitted(c)) for x, c in zip(names, cut)]))
        labels.update(p.labels)
        rows = []
        for r in p.rows:
            rows.append('{' + ', '.join('none()' if q is None else f'foot({handle[q.i]}, "{plain(labels[q.i]).upper()}", true)' if q.i == push and p.side == 'Face' and q.switch else q.control(handle[q.i], labels[q.i]) for q in r) + '}')
        heights = p.heights or [high(r) for r in p.rows]
        if not p.heights:
            room = 200 - p.high
            while sum(heights) > room and max(heights) > 48: heights = [h - 1 if h == max(heights) else h for h in heights]
            if len(heights) == 1: heights = [min(90, room)]
            if len(heights) == 2 and not p.extra: heights = [h + 14 for h in heights]
        tail = ''
        what = p.extra[0] if p.extra else ''
        if what == 'photo': tail = f', -1, picture, {p.high}'
        if what == 'sounds': tail = f', -1, sounds, {p.high}, nullptr, true'
        if what == 'env':
            statics.append(f'void env{k}(Canvas& g, const Shown& s, const Area& at) {{ draw_env(g, s, theme.dark, {", ".join(str(handle[i]) for i in p.extra[1])}, at); }}')
            tail = f', -1, env{k}, {p.high}'; k += 1
        if what == 'bars': tail = f', -1, nullptr, {p.high}, nullptr, false, {handle[p.extra[1]]}, {p.extra[2]}'
        if what == 'files':
            f = list(p.extra[1]); f = [handle[x] if j != 2 and j != 8 and x >= 0 else x for j, x in enumerate(f)]
            statics.append(f'constexpr Files files {{{", ".join(map(str, f))}}};')
            tail = f', -1, nullptr, {p.high}, nullptr, false, -1, 0, &files'
        if what == 'steps':
            hs = [handle[i] for i in p.extra[1]]
            if hs == list(range(hs[0], hs[0] + len(hs))): statics.append(f'constexpr Steps steps{k} {{{hs[0]}, {len(hs)}}};')
            else: statics.append(f'constexpr short steps{k}_at[] {{{", ".join(map(str, hs))}}};\nconstexpr Steps steps{k} {{0, {len(hs)}, steps{k}_at}};')
            tail = f', -1, nullptr, {p.high}, nullptr, false, -1, 0, nullptr, &steps{k}'; k += 1
            rows, heights = ['{none(), none(), none()}'], [0]
        lines.append(f'    {{"{p.name}", Side::{p.side}, {len(rows)}, {{\n        ' + ',\n        '.join(rows) + f'}},\n     {{{", ".join(map(str, heights))}}}{tail}}}')

    folder = ROOT / 'panels' / name
    folder.mkdir(exist_ok=True)
    line = lambda c: '{' + ', '.join(map(cpp, c)) + '}'
    title = json.loads((ROOT / 'build/upstream' / name / 'plugin.json').read_text())['name']
    picture = '' if main else 'void picture(Canvas& g, const Shown&, const Area& at) { hang(g, art, at); }\n'
    sounds = (f'void sounds(Canvas& g, const Shown& s, const Area& at) {{\n    hang(g, art, {{at.x, at.y, at.w, at.h - 50}});\n'
              f'    draw_sound(g, s, theme.face, {{at.x, at.y + at.h - 50, at.w, 50}});\n}}\n') if main else ''
    (folder / 'panel.cpp').write_text(f'''// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
//
// {plain(title)}, GreasyCratez's {'effect' if effect else 'instrument'}. Written by tools/make_panels.py from its own skin and tools/specs.py: change it there.
#include "../../kit/art.h"
#include "art.h"
using namespace kit;
namespace {{
const Theme theme {{
    {line(face)},
    {line(back)},
    {line((board_hi, board_lo, mix(board_lo, (0, 0, 0), .45), mix(board_hi, WHITE, .78), mix(board_hi, WHITE, .66), (200, 160, 70), (226, 44, 40)))},
    {{Cap::{kind}, {', '.join(map(cpp, caps))}}},
    {cpp(led)}}};
{picture}{sounds}{''.join(s + chr(10) for s in statics)}
const Page pages[] {{
''' + ',\n'.join(lines) + f'''}};
constexpr Spec panel {{&theme, pages, {len(pages)}, {len(listed)}, {handle.get(push, -1)}, {{{{-1, -1}}, {{{handle.get(push, -1)}, -1}}}}, nullptr, {{"", ""}}, {'by_section' if len(pages) > 6 else 1}}};
}} // namespace
KIT_PANEL(panel)
''')
    (folder / 'art.h').write_text(f'// Cut from the skin of {plain(title)} (GreasyCratez, MIT) by tools/make_panels.py. Do not edit.\n#pragma once\n#include "../../kit/art.h"\n'
                                  + photo(banner(skin, spec, photo_at - 4), 'art'))
    # what is not on the panel, in runs, each with why
    why = []
    for p in missing:
        reason = out_by_hand.get(p.i) or ('only shown on its own screen: a light, a meter or a line of text' if p.i in skin.touched else spec.get('unplaced', 'on no page of its own screen: what a touch plate or a hand-drawn picture there sets'))
        if why and why[-1][3] == reason and why[-1][1] == p.i - 1: why[-1][1] = p.i; why[-1][4] = p.name
        else: why.append([p.i, p.i, p.name, reason, p.name])
    text = ''.join(f'#{a}{f"-{b}" if b > a else ""} {plain(n).replace(":", "")}{f" .. {plain(m)}".replace(":", "") if b > a else ""}: {r}\n' for a, b, n, r, m in why)
    left = folder / 'left-out.txt'
    if text: left.write_text(text)
    elif left.exists(): left.unlink()
    return f'{name}: {len(pages)} pages, {len(listed)} of {len(ps)}' + (' FILES' if files else '')

def safe(name):
    import traceback
    try: return build(name)
    except Exception: return f'{name}: FAILED\n' + traceback.format_exc(limit=-3)

if __name__ == '__main__':
    with ProcessPoolExecutor(8) as pool:
        for said in pool.map(safe, sys.argv[1:] or sorted(SPECS)): print(said)
