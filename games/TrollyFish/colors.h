// TrollyFish - PC edition extras: the colour mode (the colours of the OpenWrt COLOR view) and TEAMarg in the intro.
// Made with tools/gen_colors.py from the OpenWrt edition, then the game's own hooks at the end.
#include "../../platform/teamarg.h"
enum {
  M_NONE, M_TITLE, M_TROLLY, M_BADFISH, M_JELLY, M_EEL, M_BUBBLE, M_SHOCK, M_STAR, M_POWERUP, M_WEED, M_HUD, M_TEXT, M_MENU, M_LETTERS, M_TARG,
  M_L1, M_L2, M_L3, M_L4, M_L5, M_L6, M_L7,          // the TEAMarg letters, a colour each
  M_COUNT
};
static const uint8_t COLORS[M_COUNT][3] = {
  {240, 240, 235},  // NONE
  {120, 200, 255},  // TITLE
  {255, 170, 60},  // TROLLY
  {255, 90, 90},  // BADFISH
  {240, 130, 255},  // JELLY
  {130, 230, 120},  // EEL
  {190, 235, 255},  // BUBBLE
  {255, 255, 140},  // SHOCK
  {255, 200, 90},  // STAR
  {120, 255, 200},  // POWERUP
  {80, 200, 110},  // WEED
  {255, 255, 255},  // HUD
  {255, 230, 120},  // TEXT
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
  {15, 50, 100},  // TITLE
  {110, 60, 10},  // TROLLY
  {100, 25, 25},  // BADFISH
  {90, 30, 100},  // JELLY
  {30, 80, 30},  // EEL
  {0, 0, 0},  // BUBBLE
  {0, 0, 0},  // SHOCK
  {100, 70, 10},  // STAR
  {20, 90, 60},  // POWERUP
  {0, 0, 0},  // WEED
  {0, 0, 0},  // HUD
  {90, 70, 10},  // TEXT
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
static const uint8_t IS_REGION[M_COUNT] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static const uint8_t BACKGROUND[3] = { 6, 18, 42 };
static uint8_t gameMatOf(const uint8_t *bmp, uint8_t f) {
  if (bmp == titleScreen || bmp == trollyFishTitle) return M_TITLE;
  if (bmp == Trolly_plus_mask) return M_TROLLY;
  if (bmp == badFishy_plus_mask) return M_BADFISH;
  if (bmp == jellyFish_plus_mask) return M_JELLY;
  if (bmp == eel_plus_mask) return M_EEL;
  if (bmp == bubbles_plus_mask || bmp == smallBubbles_plus_mask || bmp == bigBubble_plus_mask || bmp == bubbleBullet_plus_mask) return M_BUBBLE;
  if (bmp == shockAura) return M_SHOCK;
  if (bmp == starFish_plus_mask) return M_STAR;
  if (bmp == powerUps_plus_mask) return M_POWERUP;
  if (bmp == seaWeedSmall || bmp == seaWeedBig) return M_WEED;
  if (bmp == numbersSmall_plus_mask || bmp == numbersBig || bmp == hudAssets_plus_mask || bmp == bonusPoints_plus_mask) return M_HUD;
  if (bmp == gameOver || bmp == pause || bmp == madeBy01 || bmp == madeBy02 || bmp == madeBy03) return M_TEXT;
  if (bmp == titleMenu_plus_mask || bmp == jboxWords || bmp == soundMenu_plus_mask || bmp == jbArrow) return M_MENU;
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
