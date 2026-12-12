#ifndef ARDUBOY2_H
#define ARDUBOY2_H
// The Arduboy2 library for the PC build: same names and the same drawing, the hardware is pf_sdl.cpp.
#include "Arduino.h"
#include "pf.h"
#include <string.h>
#define WIDTH  128
#define HEIGHT 64
#define BLACK 0
#define WHITE 1
#define INVERT 2
#define LEFT_BUTTON  0x20
#define RIGHT_BUTTON 0x40
#define UP_BUTTON    0x80
#define DOWN_BUTTON  0x10
#define A_BUTTON     0x08
#define B_BUTTON     0x04
#define EEPROM_AUDIO_ON_OFF 2
#define EEPROM_STORAGE_SPACE_START 16

// Colour mode: every lit pixel remembers what drew it (a material number); the game's colors.h gives each a colour.
extern uint8_t pf_tag[64][128];
extern uint8_t pf_prim;                                     // material of drawPixel / fillRect pixels
extern uint8_t (*pf_matOf)(const uint8_t *bmp, uint8_t frame);
// PC edition: a game can show another picture in place of one of its own (Blob Attack: TEAMarg for ARDUBOY)
extern const uint8_t *(*pf_bmpSwap)(const uint8_t *bmp);
extern int16_t pf_drawX, pf_drawY;
// Pictures a game draws straight into the buffer (its own blitters): getBuffer() starts watching the buffer, and the
// next drawing call (or the frame being shown) tags the pixels that were lit since, with the material the game's
// pf_directMat gives for the bitmap byte read just before getBuffer() (last) and the lowest byte read since (minRead).
extern uint8_t (*pf_directMat)(const uint8_t *last, const uint8_t *minRead);
void pf_directStart(const uint8_t *buf);
void pf_directFinish();                          // where the picture being tagged is drawn (for pf_matOf)
static inline uint8_t pf_mat(const uint8_t *bmp, uint8_t f, int16_t x, int16_t y) {
  if (!pf_matOf) return 0;
  pf_drawX = x; pf_drawY = y;
  return pf_matOf(bmp, f);
}
static inline void pf_tagByte(int page, int x, uint8_t bits, uint8_t mat) {
  if (page < 0 || page > 7 || x < 0 || x > 127 || !bits) return;
  for (int b = 0; b < 8; b++) if (bits & (1 << b)) pf_tag[page * 8 + b][x] = mat;
}

struct Rect  { int16_t x, y; int16_t width, height; };
struct Point { int16_t x, y; };

struct EEPROMClass {
  uint8_t read(int a) { return pf_eeprom_read(a); }
  void write(int a, uint8_t v) { pf_eeprom_write(a, v); }
  void update(int a, uint8_t v) { if (pf_eeprom_read(a) != v) pf_eeprom_write(a, v); }
  template <typename T> T &get(int a, T &t) { uint8_t *p = (uint8_t *)&t; for (unsigned i = 0; i < sizeof(T); i++) p[i] = pf_eeprom_read(a + i); return t; }
  template <typename T> const T &put(int a, const T &t) { const uint8_t *p = (const uint8_t *)&t; for (unsigned i = 0; i < sizeof(T); i++) update(a + i, p[i]); return t; }
};
static EEPROMClass EEPROM;

struct ArduboyAudio {
  static void begin() {}
  static void on()  { pf_audio_set(true); }
  static void off() { pf_audio_set(false); }
  static void toggle() { pf_audio_set(!pf_audio_enabled()); }
  static bool enabled() { return pf_audio_enabled(); }
  static void saveOnOff() { pf_eeprom_write(EEPROM_AUDIO_ON_OFF, pf_audio_enabled() ? 0xAA : 0x00); }
};

class Arduboy2Base {
 public:
  ArduboyAudio audio;
  uint8_t sBuffer[WIDTH * HEIGHT / 8];
  uint8_t currentButtons = 0, previousButtons = 0, eachFrameRate = 60;
  uint16_t frameCount = 0;
  void begin() { boot(); }
  void boot() { eachFrameRate = 60; }
  void flashlight() {}
  void systemButtons() {}
  void bootLogo() {}
  void setFrameRate(uint8_t r) { eachFrameRate = r; }
  void setFrameDuration(uint8_t ms) { eachFrameRate = ms ? 1000 / ms : 60; }
  bool nextFrame() { pf_frame_wait(eachFrameRate); frameCount++; return true; }
  bool nextFrameDEV() { return nextFrame(); }
  bool everyXFrames(uint8_t n) { return frameCount % n == 0; }
  void pollButtons() { previousButtons = currentButtons; currentButtons = pf_buttons(); }
  uint8_t buttonsState() { return pf_buttons(); }
  bool pressed(uint8_t b) { return (currentButtons & b) == b; }
  bool notPressed(uint8_t b) { return (currentButtons & b) == 0; }
  bool anyPressed(uint8_t b) { return (currentButtons & b) != 0; }
  bool justPressed(uint8_t b) { return !(previousButtons & b) && (currentButtons & b); }
  bool justReleased(uint8_t b) { return (previousButtons & b) && !(currentButtons & b); }
  uint8_t *getBuffer() { if (pf_directMat) pf_directStart(sBuffer); return sBuffer; }
  void clear() { if (pf_directMat) pf_directFinish(); memset(sBuffer, 0, sizeof sBuffer); memset(pf_tag, 0, sizeof pf_tag); }
  void display() { pf_display(sBuffer); }
  void display(bool clearAfter) { pf_display(sBuffer); if (clearAfter) clear(); }
  void invert(bool) {}
  void allPixelsOn(bool) {}
  void drawPixel(int16_t x, int16_t y, uint8_t color = WHITE) {
    if (x < 0 || x > WIDTH - 1 || y < 0 || y > HEIGHT - 1) return;
    uint8_t *b = &sBuffer[(y >> 3) * WIDTH + x], m = 1 << (y & 7);
    if (color == INVERT) *b ^= m; else if (color) *b |= m; else *b &= ~m;
    if (*b & m) pf_tag[y][x] = pf_prim;
  }
  uint8_t getPixel(uint8_t x, uint8_t y) { return x < WIDTH && y < HEIGHT ? (sBuffer[(y >> 3) * WIDTH + x] >> (y & 7)) & 1 : 0; }
  void fillRect(int16_t x, int16_t y, uint8_t w, uint8_t h, uint8_t color = WHITE) {
    for (int16_t i = x; i < x + w; i++)
      for (int16_t j = y; j < y + h; j++) drawPixel(i, j, color);
  }
  void drawRect(int16_t x, int16_t y, uint8_t w, uint8_t h, uint8_t color = WHITE) {
    fillRect(x, y, w, 1, color); fillRect(x, y + h - 1, w, 1, color);
    fillRect(x, y, 1, h, color); fillRect(x + w - 1, y, 1, h, color);
  }
  void drawFastHLine(int16_t x, int16_t y, uint8_t w, uint8_t color = WHITE) { fillRect(x, y, w, 1, color); }
  void drawFastVLine(int16_t x, int16_t y, uint8_t h, uint8_t color = WHITE) { fillRect(x, y, 1, h, color); }
  void fillScreen(uint8_t color) { memset(sBuffer, color ? 0xFF : 0, sizeof sBuffer); memset(pf_tag, color ? pf_prim : 0, sizeof pf_tag); }
  void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t color = WHITE) {
    int16_t dx = x1 > x0 ? x1 - x0 : x0 - x1, dy = y1 > y0 ? y0 - y1 : y1 - y0, sx = x0 < x1 ? 1 : -1, sy = y0 < y1 ? 1 : -1, e = dx + dy;
    for (;;) { drawPixel(x0, y0, color); if (x0 == x1 && y0 == y1) break; int16_t e2 = 2 * e; if (e2 >= dy) { e += dy; x0 += sx; } if (e2 <= dx) { e += dx; y0 += sy; } }
  }
  void drawCircle(int16_t x0, int16_t y0, uint8_t r, uint8_t color = WHITE) {
    int16_t f = 1 - r, ddx = 1, ddy = -2 * r, x = 0, y = r;
    drawPixel(x0, y0 + r, color); drawPixel(x0, y0 - r, color); drawPixel(x0 + r, y0, color); drawPixel(x0 - r, y0, color);
    while (x < y) {
      if (f >= 0) { y--; ddy += 2; f += ddy; }
      x++; ddx += 2; f += ddx;
      drawPixel(x0 + x, y0 + y, color); drawPixel(x0 - x, y0 + y, color); drawPixel(x0 + x, y0 - y, color); drawPixel(x0 - x, y0 - y, color);
      drawPixel(x0 + y, y0 + x, color); drawPixel(x0 - y, y0 + x, color); drawPixel(x0 + y, y0 - x, color); drawPixel(x0 - y, y0 - x, color);
    }
  }
  void fillCircle(int16_t x0, int16_t y0, uint8_t r, uint8_t color = WHITE) {
    for (int16_t y = -r; y <= r; y++) for (int16_t x = -r; x <= r; x++) if (x * x + y * y <= r * r + r) drawPixel(x0 + x, y0 + y, color);
  }
  // Arduboy2 drawBitmap: vertical bytes, 8 rows per byte
  void drawBitmap(int16_t x, int16_t y, const uint8_t *bmp, uint8_t w, uint8_t h, uint8_t color = WHITE) {
    for (int16_t j = 0; j < h; j++) for (int16_t i = 0; i < w; i++)
      if ((bmp[(j >> 3) * w + i] >> (j & 7)) & 1) drawPixel(x + i, y + j, color);
  }
  int cpuLoad() { return 0; }
  void exitToBootloader() { pf_quit(); }
  static bool collide(Point p, Rect r) { return p.x >= r.x && p.x < r.x + r.width && p.y >= r.y && p.y < r.y + r.height; }
  static bool collide(Rect a, Rect b) { return !(b.x >= a.x + a.width || b.x + b.width <= a.x || b.y >= a.y + a.height || b.y + b.height <= a.y); }
  void initRandomSeed() { randomSeed(micros() * 2654435761u ^ millis()); }
  unsigned long generateRandomSeed() { return micros() * 2654435761u ^ millis(); }
};
class Arduboy2 : public Arduboy2Base {};
extern Arduboy2Base arduboy;
#include "Sprites.h"
#endif
