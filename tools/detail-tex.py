#!/usr/bin/env python3
"""Makes the two tiles of painted detail (rock, brush strokes) from pictures of flat materials: only the fine strokes stay, evenly strong everywhere, and the edges meet."""
import sys, cv2, numpy as np
def tile(src, dst, r, N=1024, q=62):
    a = cv2.imread(src, 0).astype("f4") / 255
    h = min(a.shape); a = cv2.resize(a[:h, (a.shape[1] - h) // 2:][:, :h], (N + 160, N + 160), interpolation=cv2.INTER_AREA)
    b = a - cv2.GaussianBlur(a, (0, 0), r); b /= np.sqrt(cv2.GaussianBlur(b * b, (0, 0), r * 4)) + .02
    F = 160; w = np.linspace(0, 1, F, dtype="f4")
    c = b[:, :N].copy(); c[:, :F] = c[:, :F] * np.sqrt(w) + b[:, N:N + F] * np.sqrt(1 - w)
    d = c[:N].copy(); d[:F] = d[:F] * np.sqrt(w)[:, None] + c[N:N + F] * np.sqrt(1 - w)[:, None]
    d = np.clip(d, -2.5, 2.5); cv2.imwrite(dst, np.clip(127.5 + d * 50 + .5, 0, 255).astype("u1"), [cv2.IMWRITE_JPEG_QUALITY, q])
tile(sys.argv[1], "assets/plus/det_rock.jpg", 12); tile(sys.argv[2], "assets/plus/det_brush.jpg", 8)
