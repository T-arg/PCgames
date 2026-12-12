// MysticBalloon - PC edition extras: the colour mode (the colours of the OpenWrt COLOR view) and TEAMarg in the intro.
// Made with tools/gen_colors.py from the OpenWrt edition, then the game's own hooks at the end.
#include "../../platform/teamarg.h"
enum {
  M_NONE, M_TITLE, M_BACKDROP, M_WALL, M_KID, M_BALLOON, M_WALKER, M_FAN, M_SPIKES, M_KEY, M_COIN, M_DOOR, M_BADGE, M_FACES, M_HUD, M_MENU, M_LETTERS, M_TARG,
  M_L1, M_L2, M_L3, M_L4, M_L5, M_L6, M_L7,          // the TEAMarg letters, a colour each
  M_COUNT
};
static const uint8_t COLORS[M_COUNT][3] = {
  {240, 240, 235},  // NONE
  {170, 150, 255},  // TITLE
  {70, 60, 120},  // BACKDROP
  {140, 120, 220},  // WALL
  {255, 170, 140},  // KID
  {255, 80, 110},  // BALLOON
  {110, 230, 110},  // WALKER
  {180, 200, 220},  // FAN
  {230, 230, 240},  // SPIKES
  {255, 215, 60},  // KEY
  {255, 225, 80},  // COIN
  {220, 150, 80},  // DOOR
  {255, 210, 90},  // BADGE
  {255, 255, 255},  // FACES
  {255, 255, 255},  // HUD
  {255, 230, 140},  // MENU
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
  {40, 30, 90},  // TITLE
  {0, 0, 0},  // BACKDROP
  {45, 35, 95},  // WALL
  {100, 50, 40},  // KID
  {110, 20, 40},  // BALLOON
  {30, 80, 30},  // WALKER
  {0, 0, 0},  // FAN
  {0, 0, 0},  // SPIKES
  {100, 75, 0},  // KEY
  {100, 80, 10},  // COIN
  {80, 45, 15},  // DOOR
  {90, 60, 10},  // BADGE
  {0, 0, 0},  // FACES
  {0, 0, 0},  // HUD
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
static const uint8_t IS_REGION[M_COUNT] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static const uint8_t BACKGROUND[3] = { 10, 8, 22 };
static uint8_t gameMatOf(const uint8_t *bmp, uint8_t f) {
  if (bmp == tileSetTwo) return f == 16 ? M_BACKDROP : M_WALL;
  if (bmp == elements) return f == 4 ? M_KEY : M_COIN;
  if (bmp == kidSprite || bmp == kidSpriteSuck_plus_mask) return M_KID;
  if (bmp == balloon_plus_mask) return M_BALLOON;
  if (bmp == walkerSprite) return M_WALKER;
  if (bmp == fan || bmp == particle || bmp == testhfan) return M_FAN;
  if (bmp == sprSpikes) return M_SPIKES;
  if (bmp == door) return M_DOOR;
  if (bmp == badgeMysticBalloon || bmp == badgeNextLevel || bmp == badgeGameOver || bmp == badgeLevel || bmp == badgePause || bmp == badgePressKey || bmp == badgeElements || bmp == badgeHighScore || bmp == badgeBorder || bmp == badgeSuper || bmp == stars || bmp == madeBy) return M_BADGE;
  if (bmp == leftGuyLeftEye || bmp == leftGuyRightEye || bmp == rightGuyEyes) return M_FACES;
  if (bmp == elementsHUD || bmp == smallMask || bmp == numbersSmall || bmp == numbersBig || bmp == numbersBigMask || bmp == numbersBigMask01) return M_HUD;
  if (bmp == mainMenu || bmp == continueMenu || bmp == jboxMenu || bmp == soundMenu || bmp == selector_plus_mask || bmp == jukeArrowL || bmp == jukeArrowR) return M_MENU;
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
  // the title picture is unpacked straight into the screen buffer, behind the menus
  if (gameState > STATE_MENU_SOUNDFX) return;
  const uint8_t *buf = arduboy.getBuffer();
  for (int y = 0; y < 64; y++) for (int x = 0; x < 128; x++)
    if (!pf_tag[y][x] && ((buf[(y >> 3) * 128 + x] >> (y & 7)) & 1)) pf_tag[y][x] = M_TITLE;
}

static struct GameColors {
  GameColors() { pf_bmpSwap = gameSwap; pf_matOf = gameMat; pf_set_colors(COLORS, M_COUNT, BACKGROUND, gameFixup); pf_set_regions(REGION_BG, IS_REGION); }
} gameColors_;
