// Sirene - PC edition extras: the colour mode (the colours of the OpenWrt COLOR view) and TEAMarg in the intro.
// Made with tools/gen_colors.py from the OpenWrt edition, then the game's own hooks at the end.
#include "../../platform/teamarg.h"
enum {
  M_NONE, M_MERMAID, M_HAIR, M_FACE, M_TRIDENT, M_TITLE, M_MAGIC, M_BUBBLE, M_FISH, M_JELLY, M_OCTOPUS, M_SHOT, M_SHARK, M_SEAHORSE, M_SHIP, M_SAIL, M_SUN, M_COLUMN, M_POWERUP, M_HUD, M_TEXT, M_MENU, M_LETTERS, M_TARG,
  M_L1, M_L2, M_L3, M_L4, M_L5, M_L6, M_L7,          // the TEAMarg letters, a colour each
  M_COUNT
};
static const uint8_t COLORS[M_COUNT][3] = {
  {240, 240, 235},  // NONE
  {120, 240, 200},  // MERMAID
  {255, 120, 90},  // HAIR
  {255, 215, 190},  // FACE
  {255, 215, 80},  // TRIDENT
  {170, 220, 255},  // TITLE
  {190, 170, 255},  // MAGIC
  {190, 235, 255},  // BUBBLE
  {255, 150, 70},  // FISH
  {240, 130, 255},  // JELLY
  {255, 90, 110},  // OCTOPUS
  {255, 240, 120},  // SHOT
  {150, 170, 200},  // SHARK
  {255, 200, 90},  // SEAHORSE
  {210, 150, 90},  // SHIP
  {240, 235, 220},  // SAIL
  {255, 240, 150},  // SUN
  {170, 180, 210},  // COLUMN
  {120, 255, 180},  // POWERUP
  {255, 255, 255},  // HUD
  {255, 220, 120},  // TEXT
  {220, 240, 255},  // MENU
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
  {20, 80, 70},  // MERMAID
  {100, 35, 20},  // HAIR
  {0, 0, 0},  // FACE
  {0, 0, 0},  // TRIDENT
  {25, 60, 110},  // TITLE
  {0, 0, 0},  // MAGIC
  {0, 0, 0},  // BUBBLE
  {100, 50, 15},  // FISH
  {90, 30, 100},  // JELLY
  {100, 25, 35},  // OCTOPUS
  {0, 0, 0},  // SHOT
  {45, 55, 75},  // SHARK
  {100, 70, 10},  // SEAHORSE
  {80, 50, 20},  // SHIP
  {90, 85, 75},  // SAIL
  {0, 0, 0},  // SUN
  {50, 55, 75},  // COLUMN
  {20, 90, 50},  // POWERUP
  {0, 0, 0},  // HUD
  {0, 0, 0},  // TEXT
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
static const uint8_t IS_REGION[M_COUNT] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static const uint8_t BACKGROUND[3] = { 5, 16, 38 };
static uint8_t gameMatOf(const uint8_t *bmp, uint8_t f) {
  if (bmp == mermaid_plus_mask || bmp == mermaidBody || bmp == mermaidFin) return M_MERMAID;
  if (bmp == mermaidHair) return M_HAIR;
  if (bmp == mermaidBlink) return M_FACE;
  if (bmp == mermaidTrident || bmp == trident) return M_TRIDENT;
  if (bmp == mermaidTitle || bmp == madeBy) return M_TITLE;
  if (bmp == magic || bmp == chargeSparkles || bmp == chargeBar_plus_mask || bmp == protectionShield || bmp == shieldX || bmp == shieldY) return M_MAGIC;
  if (bmp == bubbles || bmp == puff) return M_BUBBLE;
  if (bmp == enemyFishy_plus_mask || bmp == enemyFish_plus_mask) return M_FISH;
  if (bmp == enemyJellyfish_plus_mask) return M_JELLY;
  if (bmp == enemyOctopus_plus_mask) return M_OCTOPUS;
  if (bmp == enemyBullets) return M_SHOT;
  if (bmp == Shark) return M_SHARK;
  if (bmp == seahorse || bmp == seahorseFin || bmp == seahorseTiny) return M_SEAHORSE;
  if (bmp == pirateshipBowsprit || bmp == pirateshipCrowsnest || bmp == pirateshipYardarm || bmp == pirateshipHull) return M_SHIP;
  if (bmp == pirateshipSail || bmp == pirateSkull) return M_SAIL;
  if (bmp == sunRay) return M_SUN;
  if (bmp == columnSmall_plus_mask || bmp == columnBig_plus_mask || bmp == seaShell) return M_COLUMN;
  if (bmp == hearts) return M_OCTOPUS;
  if (bmp == powerUP_plus_mask) return M_POWERUP;
  if (bmp == numbersSmall || bmp == numbersBig || bmp == bossLife_plus_mask) return M_HUD;
  if (bmp == textGame || bmp == textOver || bmp == textHighscore || bmp == textScore || bmp == textStage || bmp == textPause || bmp == textTheEnd) return M_TEXT;
  if (bmp == menuText || bmp == jboxText || bmp == jbArrow) return M_MENU;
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
}

static struct GameColors {
  GameColors() { pf_bmpSwap = gameSwap; pf_matOf = gameMat; pf_set_colors(COLORS, M_COUNT, BACKGROUND, gameFixup); pf_set_regions(REGION_BG, IS_REGION); }
} gameColors_;
