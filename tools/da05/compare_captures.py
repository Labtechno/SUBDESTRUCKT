#!/usr/bin/env python3
"""Describe differences of two complete diagnostic capture sets; no visual acceptance verdict."""
import argparse
import csv
import sys
from pathlib import Path
import numpy as np
from PIL import Image

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('baseline', type=Path)
parser.add_argument('candidate', type=Path)
args = parser.parse_args()
images = sorted(p.relative_to(args.baseline) for p in args.baseline.rglob('*.png'))
other = sorted(p.relative_to(args.candidate) for p in args.candidate.rglob('*.png'))
if len(images) != 18 or images != other:
    raise SystemExit('Expected the same 18 capture paths in both trees')
w = csv.writer(sys.stdout, delimiter=';')
w.writerow(['image', 'max_ecart_255', 'pixels_differents', 'pixels_ecart_sup_2', 'pixels_ecart_sup_8'])
for relative in images:
    a = np.array(Image.open(args.baseline / relative).convert('RGBA')).astype(np.int16)
    b = np.array(Image.open(args.candidate / relative).convert('RGBA')).astype(np.int16)
    if a.shape != b.shape:
        raise SystemExit(f'Shape mismatch: {relative}')
    d = np.abs(a - b)
    w.writerow([str(relative), d.max(), np.any(d != 0, axis=2).sum(), np.any(d > 2, axis=2).sum(), np.any(d > 8, axis=2).sum()])
a = (args.baseline / 'nominal/perf.json').read_bytes()
b = (args.candidate / 'nominal/perf.json').read_bytes()
if a != b:
    raise SystemExit('PERFORMANCE JSON differs')
print('JSON_IDENTIQUE', file=sys.stderr)
