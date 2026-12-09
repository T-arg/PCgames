// ChickenCross - PC edition extras: the colour mode (the colours of the OpenWrt COLOR view) and TEAMarg in the intro.
// Made with tools/gen_colors.py from the OpenWrt edition, then the game's own hooks at the end.
#include "../../platform/teamarg.h"
enum {
  M_NONE, M_GRASS, M_ROAD, M_WATER, M_RUNWAY, M_DEAD, M_LOGO,
  M_CHICKEN, M_CAR, M_TRUCK, M_LOG, M_LEAF, M_BUSH, M_PLANE, M_WIND, M_CORN, M_EGG, M_HOURGLASS, M_MAGNET,
  M_GAMEOVER, M_HUD, M_MENU, M_LETTERS, M_TARG,
  M_L1, M_L2, M_L3, M_L4, M_L5, M_L6, M_L7,          // the TEAMarg letters, a colour each
  M_COUNT
};
static const uint8_t COLORS[M_COUNT][3] = {
  {245, 245, 240},  // NONE
  {95, 175, 70},  // GRASS
  {255, 230, 120},  // ROAD
  {120, 200, 255},  // WATER
  {240, 240, 240},  // RUNWAY
  {0, 0, 0},  // DEAD
  {255, 200, 60},  // LOGO
  {255, 255, 245},  // CHICKEN
  {255, 90, 80},  // CAR
  {110, 170, 255},  // TRUCK
  {215, 150, 80},  // LOG
  {130, 230, 110},  // LEAF
  {70, 190, 80},  // BUSH
  {225, 230, 240},  // PLANE
  {200, 240, 255},  // WIND
  {255, 225, 70},  // CORN
  {255, 245, 220},  // EGG
  {255, 200, 80},  // HOURGLASS
  {255, 80, 80},  // MAGNET
  {255, 160, 50},  // GAMEOVER
  {255, 255, 255},  // HUD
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
  {16, 42, 14},  // GRASS
  {34, 34, 40},  // ROAD
  {12, 36, 85},  // WATER
  {44, 44, 50},  // RUNWAY
  {0, 0, 0},  // DEAD
  {90, 40, 10},  // LOGO
  {90, 80, 70},  // CHICKEN
  {110, 25, 25},  // CAR
  {25, 45, 110},  // TRUCK
  {80, 45, 20},  // LOG
  {25, 70, 25},  // LEAF
  {15, 60, 20},  // BUSH
  {70, 75, 85},  // PLANE
  {0, 0, 0},  // WIND
  {90, 70, 10},  // CORN
  {90, 80, 60},  // EGG
  {80, 55, 10},  // HOURGLASS
  {90, 20, 20},  // MAGNET
  {90, 40, 0},  // GAMEOVER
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
static const uint8_t IS_REGION[M_COUNT] = { 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static const uint8_t BACKGROUND[3] = { 12, 10, 14 };
static uint8_t gameMatOf(const uint8_t *bmp, uint8_t f) {
  if (bmp == Chicken_plus_mask || bmp == chickenFlatSprite || bmp == titleChicken) return M_CHICKEN;
  if (bmp == carSprite) return M_CAR;
  if (bmp == truckSprite || bmp == truckRSprite) return M_TRUCK;
  if (bmp == log2Sprite || bmp == log3Sprite || bmp == log4Sprite) return M_LOG;
  if (bmp == leaf0Sprite || bmp == leaf1Sprite || bmp == leaf2Sprite || bmp == leaf3Sprite) return M_LEAF;
  if (bmp == bushSprite) return M_BUSH;
  if (bmp == planeSprite) return M_PLANE;
  if (bmp == windCalmSprite || bmp == windFly0Sprite || bmp == windFly1Sprite || bmp == windFly2Sprite) return M_WIND;
  if (bmp == cornSprite) return M_CORN;
  if (bmp == eggSprite) return M_EGG;
  if (bmp == hourSprite) return M_HOURGLASS;
  if (bmp == magnetSprite) return M_MAGNET;
  if (bmp == gameOver_plus_mask) return M_GAMEOVER;
  if (bmp == HUD_plus_mask) return M_HUD;
  if (bmp == menuWords || bmp == infoBy || bmp == infoCreated || bmp == infoJo3ri) return M_MENU;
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
  const uint8_t *buf = arduboy.getBuffer();
  // the logo on the title screens (drawLogo writes it straight into the buffer): its opaque part
  if (gameState <= STATE_MENU_PLAY)
    for (int x = 0; x < LOGO_W; x++) {
      uint8_t tb = pgm_read_byte(&logoCol[x]); int top = tb >> 3, end = 32 - (tb & 7);
      for (int y = top; y < end; y++) { uint8_t &t = pf_tag[LOGO_PAGE * 8 + y][LOGO_X + x]; if (!t) t = M_LOGO; }
    }
  if (gameState == STATE_MENU_INTRO) return;
  // the ground (drawGround): every lane band gets its own colours, the rest is grass
  uint8_t lane[64][128];
  memset(lane, M_GRASS, sizeof lane);
  int16_t vc = camY >> 3;
  for (int16_t v = vc - ROWS_BEHIND; v <= vc + ROWS_AHEAD; v++) {
    int16_t rr = relY(v);
    if (!bandVisible(rr)) continue;
    const bool dead = v < deadRow();
    const uint8_t lt = dead ? LANE_ROAD : laneAt(v).type;
    if (lt == LANE_GRASS) continue;
    const uint8_t m = dead ? M_DEAD : (lt == LANE_ROAD ? M_ROAD : (lt == LANE_WATER ? M_WATER : M_RUNWAY));
    int16_t yb = SCREEN_CY - rr - 8;
    for (int x = 0; x < 128; x++) {
      int16_t y = yb + ((x - SCREEN_CX) >> 1);
      for (int k = 0; k < 8; k++) if (y + k >= 0 && y + k < 64) lane[y + k][x] = m;
    }
  }
  for (int y = 0; y < 64; y++) for (int x = 0; x < 128; x++) if (!pf_tag[y][x]) pf_tag[y][x] = lane[y][x];
  (void)buf;
}

static struct GameColors {
  GameColors() { pf_bmpSwap = gameSwap; pf_matOf = gameMat; pf_set_colors(COLORS, M_COUNT, BACKGROUND, gameFixup); pf_set_regions(REGION_BG, IS_REGION); }
} gameColors_;
