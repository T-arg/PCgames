// YumYum - PC edition extras: the colour mode (the colours of the OpenWrt COLOR view) and TEAMarg in the intro.
// Made with tools/gen_colors.py from the OpenWrt edition, then the game's own hooks at the end.
#include "../../platform/teamarg.h"
enum {
  M_NONE, M_WALL, M_FLOOR, M_YUM, M_GHOST0, M_GHOST1, M_GHOST2, M_GHOST3, M_SCARED, M_EYES,
  M_DOT, M_BIGBALL, M_FRUIT0, M_FRUIT1, M_FRUIT2, M_FRUIT3, M_SPRING, M_BOMB, M_DOTSUP, M_BLAST,
  M_DIGITS, M_PAUSE, M_GAMEOVER, M_LOGO, M_SPARK, M_MENU, M_LETTERS, M_TARG,
  M_L1, M_L2, M_L3, M_L4, M_L5, M_L6, M_L7,          // the TEAMarg letters, a colour each
  M_COUNT
};
static const uint8_t COLORS[M_COUNT][3] = {
  {245, 245, 240},  // NONE
  {90, 140, 255},  // WALL
  {60, 60, 90},  // FLOOR
  {255, 225, 40},  // YUM
  {255, 70, 60},  // GHOST0
  {255, 150, 210},  // GHOST1
  {70, 230, 240},  // GHOST2
  {255, 170, 60},  // GHOST3
  {120, 120, 255},  // SCARED
  {255, 255, 255},  // EYES
  {255, 220, 190},  // DOT
  {255, 240, 210},  // BIGBALL
  {255, 60, 80},  // FRUIT0
  {255, 160, 40},  // FRUIT1
  {140, 230, 80},  // FRUIT2
  {200, 110, 255},  // FRUIT3
  {120, 255, 140},  // SPRING
  {255, 110, 60},  // BOMB
  {255, 120, 255},  // DOTSUP
  {255, 200, 80},  // BLAST
  {255, 255, 255},  // DIGITS
  {255, 230, 90},  // PAUSE
  {255, 160, 50},  // GAMEOVER
  {255, 225, 40},  // LOGO
  {255, 245, 160},  // SPARK
  {255, 220, 90},  // MENU
  {255, 255, 255},  // LETTERS
  {254, 250, 235},  // TARG
  {255, 80, 90},  // TEAMARG_T
  {255, 150, 50},  // TEAMARG_E
  {255, 220, 60},  // TEAMARG_A
  {110, 230, 90},  // TEAMARG_M
  {90, 160, 255},  // TEAMARG_a
  {210, 110, 255},  // TEAMARG_r
  {255, 110, 220},  // TEAMARG_g
};
static const uint8_t REGION_BG[M_COUNT][3] = {
  {0, 0, 0},  // NONE
  {18, 30, 95},  // WALL
  {0, 0, 0},  // FLOOR
  {110, 85, 0},  // YUM
  {110, 20, 20},  // GHOST0
  {105, 40, 80},  // GHOST1
  {15, 85, 95},  // GHOST2
  {105, 60, 10},  // GHOST3
  {25, 25, 120},  // SCARED
  {30, 40, 140},  // EYES
  {0, 0, 0},  // DOT
  {100, 80, 60},  // BIGBALL
  {100, 15, 25},  // FRUIT0
  {100, 55, 0},  // FRUIT1
  {35, 85, 20},  // FRUIT2
  {70, 25, 100},  // FRUIT3
  {20, 90, 35},  // SPRING
  {70, 25, 15},  // BOMB
  {90, 20, 90},  // DOTSUP
  {0, 0, 0},  // BLAST
  {0, 0, 0},  // DIGITS
  {0, 0, 0},  // PAUSE
  {90, 40, 0},  // GAMEOVER
  {120, 70, 0},  // LOGO
  {0, 0, 0},  // SPARK
  {0, 0, 0},  // MENU
  {0, 0, 0},  // LETTERS
  {0, 0, 0},  // TARG
  {0, 0, 0},  // TEAMARG_T
  {0, 0, 0},  // TEAMARG_E
  {0, 0, 0},  // TEAMARG_A
  {0, 0, 0},  // TEAMARG_M
  {0, 0, 0},  // TEAMARG_a
  {0, 0, 0},  // TEAMARG_r
  {0, 0, 0},  // TEAMARG_g
};
static const uint8_t IS_REGION[M_COUNT] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static const uint8_t BACKGROUND[3] = { 8, 8, 16 };
// a colour per ghost: find the ghost drawn at this place (the OpenWrt edition set ghostTint in the game's draw loop)
static uint8_t ghostTint() {
  for (byte i = 0; i < MAX_GHOSTS; i++) {
    const Ghost &g = ghosts[i];
    if (g.active && unitScreenX(g.px, g.py) - 9 == pf_drawX) return M_GHOST0 + (i & 3);
  }
  return M_GHOST0;
}
static uint8_t gameMatOf(const uint8_t *bmp, uint8_t f) {
  if (bmp == wallTiles_plus_mask) return M_WALL;
#if FLOOR_GRID
  if (bmp == floorTile_plus_mask) return M_FLOOR;
#endif
  if (bmp == pageSheet) return M_YUM;
  if (bmp == gpHead) return f ? M_SCARED : ghostTint();
  if (bmp == gpBase) return f >= 4 ? M_SCARED : ghostTint();
  if (bmp == gpEyes) return M_EYES;
  if (bmp == littleBalls_plus_mask) return M_DOT;
  if (bmp == bigBall_plus_mask) return M_BIGBALL;
  if (bmp == fruit_plus_mask) return M_FRUIT0 + (f & 3);
  if (bmp == spring_plus_mask) return M_SPRING;
  if (bmp == bomb_plus_mask) return M_BOMB;
  if (bmp == dots_plus_mask) return M_DOTSUP;
  if (bmp == digits_plus_mask) return M_DIGITS;
  if (bmp == pause_plus_mask) return M_PAUSE;
  if (bmp == gameOver_plus_mask) return M_GAMEOVER;
  if (bmp == titleLogo_plus_mask) return M_LOGO;
  if (bmp == titleSmall_plus_mask) return M_SPARK;
  if (bmp == menuWords || bmp == level_easy || bmp == level_normal || bmp == level_hard || bmp == text_created) return M_MENU;
  if (bmp == arduboyLetters) return M_LETTERS;
  if (bmp == T_arg) return M_TARG;
  return M_NONE;
}

// TEAMarg instead of ARDUBOY, a colour per letter in colour mode
static const uint8_t *gameSwap(const uint8_t *bmp) { return bmp == arduboyLetters ? pf_teamargLetters : bmp; }
static uint8_t gameMat(const uint8_t *bmp, uint8_t f) {
  if (bmp == pf_teamargLetters) return f < 7 ? M_L1 + f : M_LETTERS;
  if (bmp == pf_teamargWord) return M_L1;
  return gameMatOf(bmp, f);
}

// before each frame is shown: colour what the game drew straight into the screen buffer (nothing tagged it)
static void gameFixup() {
  if (gameState < STATE_GAME_PLAYING) return;
  // drawn straight into the buffer: Yum Yum's mirrored strips, mirrored scared ghosts, and the bomb blast
  const uint8_t *buf = arduboy.getBuffer();
  int16_t yx = unitScreenX(player.px, player.py) - 9, yy = unitScreenY(player.py) - 9 - SPRITE_LIFT - player.lift();
  for (int y = 0; y < 64; y++) for (int x = 0; x < 122; x++) {
    if (pf_tag[y][x] || !((buf[(y >> 3) * 128 + x] >> (y & 7)) & 1)) continue;
    uint8_t m = M_BLAST;
    if (x >= yx && x < yx + 18 && y >= yy && y < yy + 24) m = M_YUM;
    else for (byte i = 0; i < MAX_GHOSTS; i++) {
      const Ghost &g = ghosts[i];
      int16_t gx = unitScreenX(g.px, g.py) - 9, gy = unitScreenY(g.py) - 15 - SPRITE_LIFT;
      if (g.active && x >= gx && x < gx + 18 && y >= gy && y < gy + 24) { m = M_SCARED; break; }
    }
    pf_tag[y][x] = m;
  }
}

static struct GameColors {
  GameColors() { pf_bmpSwap = gameSwap; pf_matOf = gameMat; pf_set_colors(COLORS, M_COUNT, BACKGROUND, gameFixup); pf_set_regions(REGION_BG, IS_REGION); }
} gameColors_;
