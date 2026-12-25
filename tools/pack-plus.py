#!/usr/bin/env python3
"""Packs assets/plus (story, pictures, recordings of New Game+) into one file: assets/plus.dat."""
import os, struct, sys
src = sys.argv[1] if len(sys.argv) > 1 else "assets/plus"
out = sys.argv[2] if len(sys.argv) > 2 else "assets/plus.dat"
names = sorted(n for n in os.listdir(src) if not n.startswith(".") and n.rsplit(".", 1)[-1] in ("txt", "bin", "jpg", "png", "mp3", "mpg"))
with open(out, "wb") as f:
    f.write(b"PLS1" + struct.pack("<I", len(names)))
    for n in names:
        d = open(os.path.join(src, n), "rb").read(); b = n.encode()
        f.write(struct.pack("<II", len(b), len(d)) + b + d)
print(len(names), "files,", os.path.getsize(out), "bytes")
