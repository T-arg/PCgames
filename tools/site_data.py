#!/usr/bin/env python3
# Website data (docs/games.js): for each game a few screens (1-bit pixels + colour tags) and its colours.
# Screens come from test runs (PCG_SHOTS: shot_N.pgm + shot_N.tag), the colours from games/<Game>/colors.h.
#   python3 tools/site_data.py docs/games.js <key>:<Game>:<shotdir>:<name>=<frame>,... ...
import base64, json, re, sys
def colors(game):
    s = open('games/%s/colors.h' % game).read()
    def block(name):
        m = re.search(name + r'\[M_COUNT\]\[3\] = \{(.*?)\n\};', s, re.S)
        return ['#%02x%02x%02x' % tuple(map(int, x)) for x in re.findall(r'\{(\d+), (\d+), (\d+)\}', m.group(1))] if m else []
    cols = block('COLORS'); reg = block('REGION_BG')
    m = re.search(r'IS_REGION\[M_COUNT\] = \{([^}]*)\}', s)
    isr = [int(x) for x in m.group(1).split(',')] if m else [0] * len(cols)
    bg = '#%02x%02x%02x' % tuple(int(x) for x in re.search(r'BACKGROUND\[3\] = \{([^}]*)\}', s).group(1).split(','))
    return cols, reg or ['#000000'] * len(cols), isr, bg
def screen(prefix):
    d = open(prefix + '.pgm', 'rb').read()[-8192:]
    bits = bytes(int(''.join('1' if d[i + j] else '0' for j in range(8)), 2) for i in range(0, 8192, 8))
    t = open(prefix + '.tag', 'rb').read(); r = bytearray(); i = 0
    while i < 8192:
        v = t[i]; k = 1
        while i + k < 8192 and t[i + k] == v and k < 255: k += 1
        r += bytes([v, k]); i += k
    return base64.b64encode(bits).decode(), base64.b64encode(bytes(r)).decode()
out = {}
try:
    old = open(sys.argv[1]).read(); out = json.loads(old[old.index('{'):old.rindex('}') + 1])
except Exception: pass
for spec in sys.argv[2:]:
    key, game, sd, shots = spec.split(':', 3)
    cols, reg, isr, bg = colors(game)
    sc = []
    for item in shots.split(','):
        n, f = item.split('=')
        b, t = screen('%s/shot_%s' % (sd, f)); sc.append([n, b, t])
    out[key] = {'colors': cols, 'regions': reg, 'isRegion': isr, 'bg': bg, 'screens': sc}
open(sys.argv[1], 'w').write('// made by tools/site_data.py: screens and colours of every game\nconst GAMES=' + json.dumps(out, separators=(',', ':')) + ';\n')
