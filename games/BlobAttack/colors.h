// Blob Attack - PC edition extras: TEAMarg instead of ARDUBOY in the intro, and the colour mode (the second colour theme, F1): every picture gets its own colour,
// the same colours as the COLOR view of the OpenWrt edition. The blobs get theirs from their kind.
enum {
  M_NONE, M_SPLASH, M_BLIB, M_BLAB, M_BLUB, M_BLEB, M_BLOB, M_ELF, M_ELFBG, M_SCORE, M_NEXT,
  M_SPEEDUP, M_CHAIN, M_POP, M_PAUSE, M_LOSE, M_MENU, M_SELECTOR, M_BALL, M_TITLE, M_LETTERS, M_TARG,
  M_L1, M_L2, M_L3, M_L4, M_L5, M_L6, M_L7,          // the TEAMarg letters, a colour each
  M_COUNT
};
static const uint8_t COLORS[M_COUNT][3] = {
  {235, 235, 245},  // NONE
  {150, 210, 255},  // SPLASH
  {255, 80, 90},    // BLIB
  {110, 230, 90},   // BLAB
  {90, 160, 255},   // BLUB
  {255, 220, 60},   // BLEB
  {210, 110, 255},  // BLOB
  {250, 225, 205},  // ELF
  {150, 120, 110},  // ELFBG
  {255, 255, 255},  // SCORE
  {220, 220, 235},  // NEXT
  {255, 150, 50},   // SPEEDUP
  {255, 110, 220},  // CHAIN
  {255, 250, 200},  // POP
  {255, 230, 90},   // PAUSE
  {255, 90, 70},    // LOSE
  {255, 230, 120},  // MENU
  {255, 230, 120},  // SELECTOR
  {255, 250, 230},  // BALL
  {130, 220, 255},  // TITLE
  {255, 255, 255},  // LETTERS
  {254, 250, 235},  // TARG
  {255, 80, 90},    // T
  {255, 150, 50},   // E
  {255, 220, 60},   // A
  {110, 230, 90},   // M
  {90, 160, 255},   // a
  {210, 110, 255},  // r
  {255, 110, 220},  // g
};
static const uint8_t BACKGROUND[3] = { 10, 10, 18 };

// TEAMarg in the same chunky style as ARDUBOY (8 x 8 per letter, 7 letters); a r g are 2 pixels lower
static const unsigned char teamargLetters[] = {
  8, 8,
  0x03, 0x03, 0x7f, 0x7f, 0x7f, 0x03, 0x03, 0x00, 0x7f, 0x7f, 0x7f, 0x49, 0x49, 0x49, 0x41, 0x00, 0x7e, 0x7f, 0x7f, 0x09, 0x09, 0x7f, 0x7e, 0x00, 0x7f, 0x7f, 0x06, 0x0c, 0x06, 0x7f, 0x7f, 0x00, 0x20, 0x74, 0x74, 0x54, 0x54, 0x7c, 0x78, 0x00, 0x7c, 0x7c, 0x7c, 0x08, 0x0c, 0x0c, 0x08, 0x00, 0x48, 0x5c, 0x5c, 0x54, 0x54, 0x7c, 0x3c, 0x00
};
static const uint8_t *blobSwap(const uint8_t *bmp) { return bmp == arduboyLetters ? teamargLetters : bmp; }

static uint8_t blobMat(uint8_t kind) { return kind >= 1 && kind <= 5 ? M_BLIB + kind - 1 : M_NONE; }

static uint8_t blobMatOf(const uint8_t *bmp, uint8_t f) {
  if (bmp == animatedBlobs) return blobMat(f >> 2);
  if (bmp == blobsBig || bmp == blobsSmall || bmp == blobsSmallInverted) return blobMat(f);
  if (bmp == elfNormalEyes || bmp == elfPauseHead_plus_mask || bmp == elfPauseBody_plus_mask || bmp == elfPauseWand_plus_mask ||
      bmp == elfStressHead_plus_mask || bmp == elfStressBody_plus_mask || bmp == elfStressWand_plus_mask) return M_ELF;
  if (bmp == elfBackground) return M_ELFBG;
  if (bmp == numbersSmall || bmp == scoreBackground) return M_SCORE;
  if (bmp == nextBlobs_plus_mask) return M_NEXT;
  if (bmp == speed_plus_mask || bmp == up_plus_mask) return M_SPEEDUP;
  if (bmp == chain_plus_mask) return M_CHAIN;
  if (bmp == blobPop_plus_mask) return M_POP;
  if (bmp == youLose) return M_LOSE;
  if (bmp == madeBy) return M_MENU;
  if (bmp == selectorOne_plus_mask || bmp == selectorTwo_plus_mask) return M_SELECTOR;
  if (bmp == bouncingBall_plus_mask) return M_BALL;
  if (bmp == gameTitle) return M_TITLE;
  if (bmp == teamargLetters) return f < 7 ? M_L1 + f : M_LETTERS;
  if (bmp == T_arg) return M_TARG;
  return M_NONE;
}

// The big pictures (title screen, the elf) are drawn straight into the screen buffer by drawRle(),
// so nothing tagged them: give their pixels the colour of the picture that is on screen there.
static void blobFixup() {
  const uint8_t *buf = arduboy.getBuffer();
  bool playing = gameState >= STATE_GAME_PLAYING;
  bool splash = gameState != STATE_MENU_INTRO && !playing;
  for (int y = 0; y < 64; y++)
    for (int x = 0; x < 128; x++)
      if (!pf_tag[y][x] && ((buf[(y >> 3) * 128 + x] >> (y & 7)) & 1)) {
        if (gameState == STATE_GAME_PAUSE && x >= 54 && x < 77 && y < 28) pf_tag[y][x] = M_PAUSE;   // the PAUSE sign
        else if (playing && x >= 51) pf_tag[y][x] = M_ELF;
        else if (splash) pf_tag[y][x] = M_SPLASH;
      }
}

static struct BlobColors {
  BlobColors() { pf_bmpSwap = blobSwap; pf_matOf = blobMatOf; pf_set_colors(COLORS, M_COUNT, BACKGROUND, blobFixup); }
} blobColors_;
