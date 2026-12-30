#!/usr/bin/env python3
"""sheet.py <out.png> <picture.ppm...>: puts captures of FF7_CAPTURE_AT side by side, four in a row."""
import struct
import sys
import zlib
from pathlib import Path

W, H, GAP, COLUMNS = 320, 240, 4, 4


def read(path):
    data = Path(path).read_bytes()
    _, size, _, pixels = data.split(b"\n", 3)
    w, h = map(int, size.split())
    at = [x * w // W * 3 for x in range(W)]
    return [b"".join(pixels[y * h // H * w * 3 + a:][:3] for a in at) for y in range(H)]


pictures = [read(p) for p in sys.argv[2:]]
rows = []
for i in range(0, len(pictures), COLUMNS):
    line = pictures[i:i + COLUMNS]
    line += [[b"\x20\0\x20" * W] * H] * (COLUMNS - len(line))
    rows += [b"\0" + b"".join(p[y] + b"\x80\0\x80" * GAP for p in line) for y in range(H)]
    rows += [b"\0" + b"\x80\0\x80" * (W + GAP) * COLUMNS] * GAP


def chunk(kind, data):
    return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))


Path(sys.argv[1]).write_bytes(
    b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", (W + GAP) * COLUMNS, len(rows), 8, 2, 0, 0, 0)) +
    chunk(b"IDAT", zlib.compress(b"".join(rows))) + chunk(b"IEND", b""))
