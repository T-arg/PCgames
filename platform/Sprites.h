#ifndef SPRITES_H
#define SPRITES_H
// Same drawing as the Arduboy2 Sprites class, clipped to the screen:
// drawSelfMasked (OR), drawOverwrite (whole bytes replaced), drawErase (clears the set pixels), drawPlusMask.
#include "Arduboy2.h"
class Sprites {
  enum { SELF, PLUS, OVER, ERASE };
  static void put(int x, int y, const uint8_t *src, uint8_t step, uint8_t w, uint8_t pages, uint8_t mode, uint8_t mat) {
    uint8_t *buf = arduboy.getBuffer();
    int sh = y & 7, page = y >> 3;
    for (uint8_t pg = 0; pg < pages; pg++)
      for (uint8_t c = 0; c < w; c++) {
        int sx = x + c;
        if (sx < 0 || sx > 127) continue;
        const uint8_t *q = src + (pg * w + c) * step;
        uint16_t s = (uint16_t)q[0] << sh;
        uint16_t m = mode == PLUS ? (uint16_t)q[1] << sh : mode == OVER ? (uint16_t)0xFF << sh : 0;
        if (mode == ERASE) { m = s; s = 0; }
        int d = page + pg;
        if (d >= 0 && d < 8) { uint8_t *b = buf + d * 128 + sx; *b = (*b & ~(uint8_t)m) | (uint8_t)s; pf_tagByte(d, sx, (uint8_t)s, mat); }
        if (sh && d + 1 >= 0 && d + 1 < 8) { uint8_t *b = buf + (d + 1) * 128 + sx; *b = (*b & ~(uint8_t)(m >> 8)) | (uint8_t)(s >> 8); pf_tagByte(d + 1, sx, (uint8_t)(s >> 8), mat); }
      }
  }
 public:
  void drawSelfMasked(int16_t x, int16_t y, const uint8_t *bmp, uint8_t f) {
    if (pf_directMat) pf_directFinish();
    if (pf_bmpSwap) bmp = pf_bmpSwap(bmp);
    uint8_t w = bmp[0], pages = (bmp[1] + 7) >> 3;
    put(x, y, bmp + 2 + f * w * pages, 1, w, pages, SELF, pf_mat(bmp, f, x, y));
  }
  void drawOverwrite(int16_t x, int16_t y, const uint8_t *bmp, uint8_t f) {
    if (pf_directMat) pf_directFinish();
    if (pf_bmpSwap) bmp = pf_bmpSwap(bmp);
    uint8_t w = bmp[0], pages = (bmp[1] + 7) >> 3;
    put(x, y, bmp + 2 + f * w * pages, 1, w, pages, OVER, pf_mat(bmp, f, x, y));
  }
  void drawErase(int16_t x, int16_t y, const uint8_t *bmp, uint8_t f) {
    if (pf_directMat) pf_directFinish();
    if (pf_bmpSwap) bmp = pf_bmpSwap(bmp);
    uint8_t w = bmp[0], pages = (bmp[1] + 7) >> 3;
    put(x, y, bmp + 2 + f * w * pages, 1, w, pages, ERASE, 0);
  }
  void drawExternalMask(int16_t x, int16_t y, const uint8_t *bmp, const uint8_t *mask, uint8_t f, uint8_t mf) {
    if (pf_directMat) pf_directFinish();
    if (pf_bmpSwap) bmp = pf_bmpSwap(bmp);
    uint8_t w = bmp[0], pages = (bmp[1] + 7) >> 3;
    const uint8_t *s = bmp + 2 + f * w * pages, *m = mask + mf * w * pages;
    uint8_t *buf = arduboy.getBuffer(); int sh = y & 7, page = y >> 3;
    for (uint8_t pg = 0; pg < pages; pg++) for (uint8_t c = 0; c < w; c++) {
      int sx = x + c; if (sx < 0 || sx > 127) continue;
      uint16_t sv = (uint16_t)s[pg * w + c] << sh, mv = (uint16_t)m[pg * w + c] << sh; int d = page + pg;
      if (d >= 0 && d < 8) { uint8_t *b = buf + d * 128 + sx; *b = (*b & ~(uint8_t)mv) | ((uint8_t)sv & (uint8_t)mv); pf_tagByte(d, sx, (uint8_t)sv & (uint8_t)mv, pf_mat(bmp, f, x, y)); }
      if (sh && d + 1 >= 0 && d + 1 < 8) { uint8_t *b = buf + (d + 1) * 128 + sx; *b = (*b & ~(uint8_t)(mv >> 8)) | ((uint8_t)(sv >> 8) & (uint8_t)(mv >> 8)); pf_tagByte(d + 1, sx, (uint8_t)(sv >> 8) & (uint8_t)(mv >> 8), pf_mat(bmp, f, x, y)); }
    }
  }
  void drawPlusMask(int16_t x, int16_t y, const uint8_t *bmp, uint8_t f) {
    if (pf_directMat) pf_directFinish();
    if (pf_bmpSwap) bmp = pf_bmpSwap(bmp);
    uint8_t w = bmp[0], pages = (bmp[1] + 7) >> 3;
    put(x, y, bmp + 2 + f * w * pages * 2, 2, w, pages, PLUS, pf_mat(bmp, f, x, y));
  }
};
#endif
