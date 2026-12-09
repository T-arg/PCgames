#!/usr/bin/env python3
# Makes the start of a game's colors.h from the OpenWrt edition's materials.h + material_ids.h:
# the material numbers, a colour per material, region backgrounds, and the picture -> material function.
#   python3 tools/gen_colors.py <openWRT game>/src/platform <Game>  > games/<Game>/colors.h
import re, sys
d, game = sys.argv[1], sys.argv[2]
ids = open(d + '/material_ids.h').read()
enum = re.search(r'enum\s*\{(.*?)\};', ids, re.S).group(1).strip()
names = [n.strip() for n in re.sub(r'//[^\n]*', '', enum).replace('\n', ' ').split(',') if n.strip()]
mat = open(d + '/materials.h').read()
rows = re.findall(r'/\*\s*(\w+)\s*\*/\s*\{\s*\{([^}]*)\},\s*\{([^}]*)\},\s*(\d+),\s*(\d+),', mat)
bg = re.search(r'BACKGROUND\[3\]\s*=\s*\{([^}]*)\}', mat).group(1)
body = re.search(r'uint8_t matOf\(const uint8_t \*bmp, uint8_t f\) \{(.*?)\n\}', mat, re.S).group(1)
helpers = re.search(r'BACKGROUND\[3\][^\n]*\n(.*?)uint8_t matOf', mat, re.S).group(1).strip()
assert len(rows) == len(names) - 1, (len(rows), names)
o = []
o.append('// %s - PC edition extras: the colour mode (the colours of the OpenWrt COLOR view) and TEAMarg in the intro.' % game)
o.append('// Made with tools/gen_colors.py from the OpenWrt edition, then the game\'s own hooks at the end.')
o.append('#include "../../platform/teamarg.h"')
o.append('enum {\n  ' + enum.replace('M_COUNT', 'M_L1, M_L2, M_L3, M_L4, M_L5, M_L6, M_L7,          // the TEAMarg letters, a colour each\n  M_COUNT') + '\n};')
RAIN = ['255, 80, 90', '255, 150, 50', '255, 220, 60', '110, 230, 90', '90, 160, 255', '210, 110, 255', '255, 110, 220']
rows = rows + [('TEAMARG_' + 'TEAMarg'[i], RAIN[i], '0, 0, 0', '0', '0') for i in range(7)]
o.append('static const uint8_t COLORS[M_COUNT][3] = {')
o += ['  {%s},  // %s' % (r[1].strip(), r[0]) for r in rows]
o.append('};')
o.append('static const uint8_t REGION_BG[M_COUNT][3] = {')
o += ['  {%s},  // %s' % (r[2].strip(), r[0]) for r in rows]
o.append('};')
o.append('static const uint8_t IS_REGION[M_COUNT] = { %s };' % ', '.join(r[4] for r in rows))
o.append('static const uint8_t BACKGROUND[3] = {%s};' % bg)
if helpers: o.append(helpers)
o.append('static uint8_t gameMatOf(const uint8_t *bmp, uint8_t f) {' + body + '\n}')
word = 'arduboyWord' in body
o.append('''
// TEAMarg instead of ARDUBOY, a colour per letter in colour mode
static const uint8_t *gameSwap(const uint8_t *bmp) { return bmp == %s ? %s : bmp; }
static uint8_t gameMat(const uint8_t *bmp, uint8_t f) {
  if (bmp == pf_teamargLetters) return f < 7 ? M_L1 + f : M_LETTERS;
  if (bmp == pf_teamargWord) return M_L1;
  return gameMatOf(bmp, f);
}''' % (('arduboyWord', 'pf_teamargWord') if word else ('arduboyLetters', 'pf_teamargLetters')))
o.append('''
// before each frame is shown: colour what the game drew straight into the screen buffer (nothing tagged it)
static void gameFixup() {''' + ('''
  for (int y = 0; y < 64; y++) for (int x = 0; x < 128; x++)          // the TEAMarg word: a colour per letter
    if (pf_tag[y][x] == M_L1) { int l = (x - 36) / 8; pf_tag[y][x] = M_L1 + (l < 0 ? 0 : l > 6 ? 6 : l); }''' if word else '') + '''
}

static struct GameColors {
  GameColors() { pf_bmpSwap = gameSwap; pf_matOf = gameMat; pf_set_colors(COLORS, M_COUNT, BACKGROUND, gameFixup); pf_set_regions(REGION_BG, IS_REGION); }
} gameColors_;''')
print('\n'.join(o))
