// VirusLQP79 - PC edition extras: the colour mode (the colours of the OpenWrt COLOR view) and TEAMarg in the intro.
// Made with tools/gen_colors.py from the OpenWrt edition, then the game's own hooks at the end.
#include "../../platform/teamarg.h"
enum {
  M_NONE, M_TITLE, M_TILES, M_AMY, M_ZOMBIE, M_SURVIVOR, M_PICKUP, M_EXIT, M_HUD, M_TEXT, M_MENU, M_LETTERS, M_TARG,
  M_L1, M_L2, M_L3, M_L4, M_L5, M_L6, M_L7,          // the TEAMarg letters, a colour each
  M_COUNT
};
static const uint8_t COLORS[M_COUNT][3] = {
  {240, 240, 235},  // NONE
  {170, 240, 140},  // TITLE
  {120, 140, 170},  // TILES
  {255, 150, 190},  // AMY
  {140, 230, 90},  // ZOMBIE
  {110, 200, 255},  // SURVIVOR
  {255, 220, 70},  // PICKUP
  {255, 140, 60},  // EXIT
  {255, 255, 255},  // HUD
  {255, 90, 80},  // TEXT
  {235, 255, 200},  // MENU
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
  {30, 70, 25},  // TITLE
  {30, 36, 50},  // TILES
  {100, 40, 70},  // AMY
  {35, 80, 20},  // ZOMBIE
  {25, 60, 100},  // SURVIVOR
  {100, 80, 10},  // PICKUP
  {100, 50, 10},  // EXIT
  {0, 0, 0},  // HUD
  {90, 20, 15},  // TEXT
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
static const uint8_t IS_REGION[M_COUNT] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static const uint8_t BACKGROUND[3] = { 10, 12, 10 };
static uint8_t gameMatOf(const uint8_t *bmp, uint8_t f) {
  if (bmp == titleScreen00 || bmp == titleScreen01) return M_AMY;
  if (bmp == titleScreen02 || bmp == titleScreen03) return M_TITLE;
  if (bmp == tileset) return M_TILES;
  if (bmp == playerAmy || bmp == playerAmyMask) return M_AMY;
  if (bmp == enemyZombie || bmp == enemyZombieMask || bmp == zombieTwo || bmp == zombieTwoMask) return M_ZOMBIE;
  if (bmp == survivor || bmp == survivorMask) return M_SURVIVOR;
  if (bmp == collectables_plus_mask || bmp == dotMask) return M_PICKUP;
  if (bmp == exitOpen || bmp == exitOpenMask || bmp == exitClosed || bmp == exitClosedMask) return M_EXIT;
  if (bmp == numbersTiny || bmp == numbersSmall_plus_mask || bmp == numbersBig || bmp == HUD_plus_mask || bmp == coolDownLine_plus_mask) return M_HUD;
  if (bmp == gameOver || bmp == textMayhem || bmp == textNormal || bmp == nextLevel || bmp == bonusPoints || bmp == pressKey || bmp == pause || bmp == youWon || bmp == help_plus_mask) return M_TEXT;
  if (bmp == menuText || bmp == jboxText || bmp == smallMask || bmp == madeBy00 || bmp == madeBy01 || bmp == madeBy02 || bmp == jbArrow) return M_MENU;
  if (bmp == arduboyWord) return M_LETTERS;
  if (bmp == T_arg) return M_TARG;
  return M_NONE;
}

// TEAMarg instead of ARDUBOY, a colour per letter in colour mode
static const uint8_t *gameSwap(const uint8_t *bmp) { return bmp == arduboyWord ? pf_teamargWord : bmp; }
static uint8_t gameMat(const uint8_t *bmp, uint8_t f) {
  if (bmp == pf_teamargLetters) return f < 7 ? M_L1 + f : M_LETTERS;
  if (bmp == pf_teamargWord) return M_L1;
  return gameMatOf(bmp, f);
}

// before each frame is shown: colour what the game drew straight into the screen buffer (nothing tagged it)
static void gameFixup() {
  for (int y = 0; y < 64; y++) for (int x = 0; x < 128; x++)          // the TEAMarg word: a colour per letter
    if (pf_tag[y][x] == M_L1) { int l = (x - 36) / 8; pf_tag[y][x] = M_L1 + (l < 0 ? 0 : l > 6 ? 6 : l); }
  if (gameState != STATE_GAME_PLAYING) return;
  // drawFlipped() puts the mirrored Amy and zombies straight into the buffer
  const uint8_t *buf = arduboy.getBuffer();
  int px = coolGirl.x - mapPositionX, py = coolGirl.y - mapPositionY;
  for (int y = 0; y < 64; y++) for (int x = 0; x < 128; x++) {
    if (pf_tag[y][x] || !((buf[(y >> 3) * 128 + x] >> (y & 7)) & 1)) continue;
    if (x >= px && x < px + 16 && y >= py && y < py + 16) { pf_tag[y][x] = M_AMY; continue; }
    for (byte id = 0; id < ZOMBIE_MAX; id++) {
      const Enemy &z = zombies[id];
      int zx = z.x - mapPositionX, zy = z.y - mapPositionY;
      if (z.active && x >= zx && x < zx + 16 && y >= zy && y < zy + 16) { pf_tag[y][x] = M_ZOMBIE; break; }
    }
  }
}

static struct GameColors {
  GameColors() { pf_bmpSwap = gameSwap; pf_matOf = gameMat; pf_set_colors(COLORS, M_COUNT, BACKGROUND, gameFixup); pf_set_regions(REGION_BG, IS_REGION); }
} gameColors_;
