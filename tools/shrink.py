#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
"""Packs PNG files again with the same pixels: python3 tools/shrink.py FILE... The SDK's preview writes them uncompressed."""
import struct, sys, zlib
from pathlib import Path


def chunks(data):
    at = 8
    while at < len(data):
        size, kind = struct.unpack('>I4s', data[at:at + 8])
        yield kind, data[at + 8:at + 8 + size]
        at += 12 + size


def chunk(kind, body): return struct.pack('>I', len(body)) + kind + body + struct.pack('>I', zlib.crc32(kind + body))


for name in sys.argv[1:]:
    path = Path(name)
    data = path.read_bytes()
    parts = list(chunks(data))
    head = next(b for k, b in parts if k == b'IHDR')
    width, height, depth, colour, _, _, interlaced = struct.unpack('>IIBBBBB', head)
    if (depth, colour, interlaced) != (8, 2, 0): continue # not the preview's own
    raw = zlib.decompress(b''.join(b for k, b in parts if k == b'IDAT'))
    line = 1 + width * 3
    rows = [raw[i * line:(i + 1) * line] for i in range(height)]
    if any(r[0] for r in rows): continue # packed already
    pixels = [r[1:] for r in rows]
    colours = {}
    for r in pixels:
        for x in range(0, len(r), 3): colours.setdefault(r[x:x + 3], len(colours))
    tries = []
    above = bytes(width * 3)
    up = bytearray()
    for r in pixels:
        up += b'\2' + bytes((a - b) & 255 for a, b in zip(r, above))
        above = r
    tries.append((head, [], bytes(up)))
    tries.append((head, [], raw))
    if len(colours) <= 256:
        indexed = b''.join(b'\0' + bytes(colours[r[x:x + 3]] for x in range(0, len(r), 3)) for r in pixels)
        tries.append((struct.pack('>IIBBBBB', width, height, 8, 3, 0, 0, 0), [(b'PLTE', b''.join(colours))], indexed))
    made = [data[:8] + chunk(b'IHDR', h) + b''.join(chunk(k, b) for k, b in more) + chunk(b'IDAT', zlib.compress(body, 9)) + chunk(b'IEND', b'')
            for h, more, body in tries]
    best = min(made, key=len)
    if len(best) < len(data): path.write_bytes(best)
