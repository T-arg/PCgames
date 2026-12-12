// EscaperDroid - PC edition extras: the colour mode (the colours of the OpenWrt COLOR view) and TEAMarg in the intro.
// Made with tools/gen_colors.py from the OpenWrt edition, then the game's own hooks at the end.
#include "../../platform/teamarg.h"
enum {
  M_NONE, M_FLOOR, M_BOX, M_SPIKE, M_PYRAMID, M_PIT, M_EXIT,
  M_EN_BOX, M_EN_FLYER, M_EN_MOVER, M_EN_SHOOTER,
  M_DROID, M_OBJECT, M_WALL, M_DOOR, M_DOOR_CLOSED, M_BEAM,
  M_HUD, M_HUD_WHITE, M_HUD_BLACK, M_FONT, M_SELECTOR, M_LOGO, M_LETTERS, M_TARG,
  M_L1, M_L2, M_L3, M_L4, M_L5, M_L6, M_L7,          // the TEAMarg letters, a colour each
  M_COUNT
};
static const uint8_t COLORS[M_COUNT][3] = {
  {235, 235, 235},  // NONE
  {240, 222, 190},  // FLOOR
  {240, 165, 80},  // BOX
  {255, 90, 80},  // SPIKE
  {215, 120, 240},  // PYRAMID
  {90, 80, 80},  // PIT
  {130, 240, 130},  // EXIT
  {255, 120, 80},  // EN_BOX
  {255, 210, 70},  // EN_FLYER
  {240, 100, 220},  // EN_MOVER
  {255, 80, 80},  // EN_SHOOTER
  {110, 230, 255},  // DROID
  {255, 210, 100},  // OBJECT
  {150, 170, 200},  // WALL
  {235, 185, 100},  // DOOR
  {255, 100, 80},  // DOOR_CLOSED
  {130, 255, 225},  // BEAM
  {255, 205, 80},  // HUD
  {255, 255, 255},  // HUD_WHITE
  {160, 160, 185},  // HUD_BLACK
  {255, 230, 160},  // FONT
  {110, 230, 255},  // SELECTOR
  {255, 175, 70},  // LOGO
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
  {74, 58, 50},  // FLOOR
  {85, 45, 15},  // BOX
  {90, 20, 20},  // SPIKE
  {65, 25, 80},  // PYRAMID
  {20, 18, 18},  // PIT
  {20, 70, 25},  // EXIT
  {85, 40, 26},  // EN_BOX
  {85, 70, 23},  // EN_FLYER
  {80, 33, 73},  // EN_MOVER
  {85, 26, 26},  // EN_SHOOTER
  {20, 70, 95},  // DROID
  {90, 60, 15},  // OBJECT
  {30, 36, 52},  // WALL
  {80, 50, 15},  // DOOR
  {90, 25, 20},  // DOOR_CLOSED
  {0, 0, 0},  // BEAM
  {0, 0, 0},  // HUD
  {0, 0, 0},  // HUD_WHITE
  {0, 0, 0},  // HUD_BLACK
  {0, 0, 0},  // FONT
  {0, 0, 0},  // SELECTOR
  {80, 40, 10},  // LOGO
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
static const uint8_t IS_REGION[M_COUNT] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static const uint8_t BACKGROUND[3] = { 12, 10, 14 };
static uint8_t gameMatOf(const uint8_t *bmp, uint8_t f) {
  if (bmp == floorTile_plus_mask) { static const uint8_t k[8] = { M_FLOOR, M_BOX, M_SPIKE, M_PYRAMID, M_PIT, M_EXIT, M_EXIT, M_EXIT }; return k[f & 7]; }
  if (bmp == enemies_plus_mask) return M_EN_BOX + ((f >> 2) & 3);
  if (bmp == droid_plus_mask) return M_DROID;
  if (bmp == elements_plus_mask) return M_OBJECT;
  if (bmp == wallPartsV3) return M_WALL;
  if (bmp == doorPostBig_plus_mask || bmp == doorPostSmall_plus_mask || bmp == doorLintel_plus_mask) return M_DOOR;
  if (bmp == doorClossed_plus_mask) return M_DOOR_CLOSED;
  if (bmp == transportBeams_plus_mask) return M_BEAM;
  if (bmp == hudWhiteCard) return M_HUD_WHITE;
  if (bmp == hudBlackCard) return M_HUD_BLACK;
  if (bmp == hudLife || bmp == hudBullet || bmp == hudMask_plus_mask) return M_HUD;
  if (bmp == font) return M_FONT;
  if (bmp == selector_plus_mask) return M_SELECTOR;
  if (bmp == escaperDroid) return M_LOGO;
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

// drawFlip() (the mirrored sheets: droid, enemies, doors) writes straight into the buffer. It reads the width and
// height of the sheet, then gets the buffer: "last" is the height byte, so the sheet starts one byte before it.
// The lowest byte read after that is the start of the stored frame, which tells the enemy kind.
static uint8_t gameDirectMat(const uint8_t *last, const uint8_t *minRead) {
  if (!last) return 0;
  const uint8_t *bmp = last - 1;
  if (bmp == enemies_plus_mask) {
    unsigned frameBytes = bmp[0] * ((bmp[1] + 7) >> 3) * 2;
    if (minRead >= bmp + 2 && minRead < bmp + 2 + 64 * frameBytes) {
      unsigned stored = (minRead - bmp - 2) / frameBytes;          // = f >> 1
      return M_EN_BOX + ((stored >> 1) & 3);                       // the kind is (f >> 2) & 3
    }
    return M_EN_BOX;
  }
  if (bmp == droid_plus_mask || bmp == doorPostBig_plus_mask || bmp == doorPostSmall_plus_mask ||
      bmp == doorLintel_plus_mask || bmp == doorClossed_plus_mask) return gameMatOf(bmp, 0);
  return 0;
}

static struct GameColors {
  GameColors() { pf_bmpSwap = gameSwap; pf_matOf = gameMat; pf_set_colors(COLORS, M_COUNT, BACKGROUND, gameFixup); pf_set_regions(REGION_BG, IS_REGION); pf_directMat = gameDirectMat; }
} gameColors_;
