#!/usr/bin/env python3
# Two notices are seen so close that the board around them is cut off on one side. Its wooden beam is there on the other side: turned over, it closes the frame.
# Works on src/panels_data.cpp, after tools/panels.cpp and tools/embed-panels.sh; running it again changes nothing.   panel-beams.py [src/panels_data.cpp]
import os, re, struct, sys

# picture (sceneKey), side (0 left, 1 right), first and last cell of the beam counted from the outer edge, how far its copy is shifted (cells of 2 dots)
BEAMS = [(0xc6c65d28f550fe6d, 0, 13, 50, 279), (0xe5503851cefa3560, 1, 14, 50, 280)]

path = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), '../src/panels_data.cpp')
text = open(path).read()
head, body, tail = re.match(r'(.*?panelData\[\]=\{)([0-9,]*)(\};.*)', text, re.S).groups()
b = bytes(int(v) for v in body.split(','))
assert b[:4] == b'PNL2'
out = bytearray(b[:8])
q = 8
for _ in range(struct.unpack_from('<I', b, 4)[0]):
    start = q
    lib, side, key, m, h, donor, n = struct.unpack_from('<HBQBHHB', b, q)
    q += 17
    pieces = [struct.unpack_from('<hbB', b, q + 4 * i) for i in range(n)]
    q += 4 * n
    rows = []
    while len(rows) < h:
        if b[q] == 255:
            q += 1
            rows.append(list(rows[-1]))
            continue
        row = []
        while len(row) < m:
            row += [b[q]] * b[q + 1]
            q += 2
        rows.append(row)
    beam = next((t for t in BEAMS if t[:2] == (key, side)), None)
    if not beam:
        out += b[start:q]
        continue
    copy, near = (beam[4], 0, 1), (0, 0, 1)  # the beam, and the ground of the board right beside the old edge
    for piece in (copy, near):
        if piece not in pieces:
            pieces.append(piece)
    for row in rows:
        row[beam[2]:beam[3]] = [pieces.index(copy)] * (beam[3] - beam[2])
        row[beam[3]:] = [pieces.index(near)] * (m - beam[3])
    used = sorted({v for row in rows for v in row})
    out += struct.pack('<HBQBHHB', lib, side, key, m, h, donor, len(used)) + b''.join(struct.pack('<hbB', *pieces[v]) for v in used)
    for i, row in enumerate(rows):
        if i and row == rows[i - 1]:
            out.append(255)
            continue
        x = 0
        while x < m:
            e = x
            while e < m and row[e] == row[x]:
                e += 1
            out += bytes((used.index(row[x]), e - x))
            x = e
assert q == len(b)
open(path, 'w').write(head + ','.join(map(str, out)) + tail)
print(len(b), '->', len(out), 'bytes')
