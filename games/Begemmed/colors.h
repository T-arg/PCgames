// Begemmed - PC edition extras: the colour mode (the colours of the OpenWrt COLOR view) and TEAMarg in the intro.
// Made with tools/gen_colors.py from the OpenWrt edition, then the game's own hooks at the end.
#include "../../platform/teamarg.h"
enum {
  M_NONE, M_SELECTOR, M_GEM1, M_GEM2, M_GEM3, M_GEM4, M_GEM5, M_GEM6, M_GEM7, M_GEM8, M_SPLASH, M_MACHINE, M_GAUGE, M_SMOKE, M_NUMBERS, M_MENU, M_LETTERS, M_TARG,
  M_L1, M_L2, M_L3, M_L4, M_L5, M_L6, M_L7,          // the TEAMarg letters, a colour each
  M_COUNT
};
static const uint8_t COLORS[M_COUNT][3] = {
  {240, 240, 235},  // NONE
  {255, 255, 255},  // SELECTOR
  {255, 70, 70},  // GEM1
  {255, 160, 40},  // GEM2
  {255, 230, 60},  // GEM3
  {90, 230, 90},  // GEM4
  {70, 220, 240},  // GEM5
  {90, 130, 255},  // GEM6
  {200, 100, 255},  // GEM7
  {240, 240, 250},  // GEM8
  {255, 200, 90},  // SPLASH
  {215, 160, 90},  // MACHINE
  {255, 90, 70},  // GAUGE
  {170, 170, 180},  // SMOKE
  {255, 255, 255},  // NUMBERS
  {255, 225, 110},  // MENU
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
  {0, 0, 0},  // SELECTOR
  {85, 23, 23},  // GEM1
  {85, 53, 13},  // GEM2
  {85, 76, 20},  // GEM3
  {30, 76, 30},  // GEM4
  {23, 73, 80},  // GEM5
  {30, 43, 85},  // GEM6
  {66, 33, 85},  // GEM7
  {80, 80, 83},  // GEM8
  {80, 50, 10},  // SPLASH
  {70, 45, 20},  // MACHINE
  {0, 0, 0},  // GAUGE
  {0, 0, 0},  // SMOKE
  {0, 0, 0},  // NUMBERS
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
static const uint8_t BACKGROUND[3] = { 12, 10, 16 };
static uint8_t gameMatOf(const uint8_t *bmp, uint8_t f) {
  if (bmp == gemsSmall_plus_mask) return f ? M_GEM1 + ((f - 1) & 7) : M_SELECTOR;
  if (bmp == splashScreen || bmp == title) return M_SPLASH;
  if (bmp == backGround || bmp == tubes || bmp == pump || bmp == gear || bmp == bellow || bmp == timerTube || bmp == timerMask) return M_MACHINE;
  if (bmp == gaugeNeedle) return M_GAUGE;
  if (bmp == smoke) return M_SMOKE;
  if (bmp == numbersSmall || bmp == numbersBig || bmp == numberMask) return M_NUMBERS;
  if (bmp == mainMenu || bmp == jboxWords || bmp == gameWords || bmp == madeBy || bmp == selector_plus_mask) return M_MENU;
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
}

static struct GameColors {
  GameColors() { pf_bmpSwap = gameSwap; pf_matOf = gameMat; pf_set_colors(COLORS, M_COUNT, BACKGROUND, gameFixup); pf_set_regions(REGION_BG, IS_REGION); }
} gameColors_;
