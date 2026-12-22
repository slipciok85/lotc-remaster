#!/usr/bin/env python3
"""Packs two Real-ESRGAN compact models (BSD-3-Clause, https://github.com/xinntao/Real-ESRGAN) into assets/hd.dat as half floats.
usage: hd-weights.py realesr-general-x4v3.pth realesr-animevideov3.pth assets/hd.dat"""
import zipfile, pickle, io, sys, struct, collections
import numpy as np
def load(p):
    z = zipfile.ZipFile(p); root = [n for n in z.namelist() if n.endswith('data.pkl')][0][:-8]
    def build(st, off, size, stride, *a):
        d = np.frombuffer(z.read(root + 'data/' + st[0]), st[1]); return np.lib.stride_tricks.as_strided(d[off:], size, [x * d.itemsize for x in stride]).copy()
    class U(pickle.Unpickler):  # only plain tensors are accepted, nothing in the file is executed
        def find_class(s, m, n):
            t = {('torch._utils', '_rebuild_tensor_v2'): build, ('collections', 'OrderedDict'): collections.OrderedDict, ('torch', 'FloatStorage'): '<f4', ('torch', 'HalfStorage'): '<f2'}
            if (m, n) not in t: raise pickle.UnpicklingError(m + '.' + n)
            return t[(m, n)]
        def persistent_load(s, t): return (t[2], t[1])
    d = U(io.BytesIO(z.read(root + 'data.pkl'))).load(); return d.get('params_ema', d.get('params', d))
out = b'HDN1'
for p in sys.argv[1:3]:
    d = load(p); n = sorted(int(k.split('.')[1]) for k in d if k.endswith('.bias')); out += struct.pack('<I', len(n))
    for i in n:
        w = d[f'body.{i}.weight']; out += struct.pack('<HH', w.shape[1], w.shape[0]) + w.astype('<f2').tobytes() + d[f'body.{i}.bias'].astype('<f2').tobytes()
        if i != n[-1]: out += d[f'body.{i+1}.weight'].astype('<f2').tobytes()
open(sys.argv[3], 'wb').write(out)
