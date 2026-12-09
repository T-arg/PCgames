#!/usr/bin/env python3
# A 1024 x 1024 app icon from a colour-mode test screen: a square crop, big pixels on a rounded tile.
#   python3 tools/make_icon.py <shot prefix> games/<Game>/colors.h x y size games/<Game>/icon.png
import re, sys
from PIL import Image, ImageDraw
pre, ch, x0, y0, S, out = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4]), int(sys.argv[5]), sys.argv[6]
s = open(ch).read()
def block(name):
    m = re.search(name + r'\[M_COUNT\]\[3\] = \{(.*?)\n\};', s, re.S)
    return [tuple(map(int, x)) for x in re.findall(r'\{(\d+), (\d+), (\d+)\}', m.group(1))] if m else []
cols = block('COLORS'); reg = block('REGION_BG') or [(0, 0, 0)] * len(cols)
m = re.search(r'IS_REGION\[M_COUNT\] = \{([^}]*)\}', s); isr = [int(v) for v in m.group(1).split(',')] if m else [0] * len(cols)
bg = tuple(int(v) for v in re.search(r'BACKGROUND\[3\] = \{([^}]*)\}', s).group(1).split(','))
t = open(pre + '.tag', 'rb').read(); p = open(pre + '.pgm', 'rb').read()[-8192:]
ic = Image.new('RGBA', (1024, 1024), (0, 0, 0, 0)); d = ImageDraw.Draw(ic)
d.rounded_rectangle([40, 40, 984, 984], radius=200, fill=bg + (255,))
cell = (944 - 120) // S; off = 40 + 60 + ((944 - 120) - cell * S) // 2
for y in range(S):
    for x in range(S):
        if not (0 <= x0 + x < 128 and 0 <= y0 + y < 64): continue
        j = (y0 + y) * 128 + x0 + x; k = t[j] if t[j] < len(cols) else 0
        c = cols[k] if p[j] else (reg[k] if isr[k] else None)
        if c: d.rectangle([off + x * cell, off + y * cell, off + x * cell + cell - 3, off + y * cell + cell - 3], fill=c + (255,))
ic.save(out)
