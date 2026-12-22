#!/usr/bin/env python3
"""Turns the trained video network (PyTorch state dict) into src/vnet_data.cpp.  usage: video-net.py net.pt src/vnet_data.cpp"""
import sys, torch, numpy as np
d = torch.load(sys.argv[1], weights_only=True); v = []
for i in range(6): v += [d[f'c.{i}.weight'].numpy().astype('<f2').ravel(), d[f'c.{i}.bias'].numpy().astype('<f2').ravel()]
v = np.concatenate(v).view('<u2')
with open(sys.argv[2], 'w') as f:
    f.write('// Weights of the video network, made by tools/video-net.py.\nextern const int kVidNetN=%d; extern const unsigned short kVidNet[]={\n' % len(v))
    for i in range(0, len(v), 24): f.write(','.join(map(str, v[i:i+24])) + ',\n')
    f.write('};\n')
print(len(v), 'values')
