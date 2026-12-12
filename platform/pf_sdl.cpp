// The PC platform for TEAM a.r.g. Arduboy games: screen, buttons, timing, EEPROM and sound with SDL2.
// Runs on Linux, Raspberry Pi, macOS and Windows. The game itself is the Arduboy source, almost untouched.
//
// Keys     move: arrows or WASD   A: Z, J or Space   B: X, K or Enter
//          F1 colour theme (white, colour, amber, green, ice, LCD)   F2 pixel grid   F3 sound: clean / speaker   M mute
//          F11 or Alt+Enter fullscreen   Esc menu
// Gamepad  d-pad or left stick, A/X = A, B/Y = B
#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "pf.h"
#include "font5x7.h"

#ifndef PCG_NAME
#define PCG_NAME "ArduboyGame"
#endif
#ifndef PCG_TITLE
#define PCG_TITLE PCG_NAME
#endif

void setup();
void loop();

// ---------------------------------------------------------------- state
static SDL_Window *win;
static SDL_Renderer *ren;
static SDL_Texture *tex;
static SDL_AudioDeviceID adev;
static SDL_GameController *pad;
static char prefDir[1024];

static uint8_t eeprom[1024];
static bool eepromLoaded, eepromDirty;
static bool audioOn = true;

static pf_synth synths[4];
static int nSynths;

struct Theme { const char *name; uint32_t fg, bg; };
static const Theme themes[] = {
  { "OLED white", 0xFFFFFF, 0x000000 },
  { "Colour",     0xFFFFFF, 0x0A0A12 },              // every picture in its own colour (the game's colors.h)
  { "Amber",      0xFFB000, 0x140C00 },
  { "Green",      0x40FF70, 0x001408 },
  { "Ice blue",   0x80DCFF, 0x00101C },
  { "Pocket LCD", 0x1E2C18, 0x9CB88A },
};
static const int nThemes = sizeof themes / sizeof themes[0];

static const int COLOUR = 1;                           // the theme number of the colour mode

// colour mode
uint8_t pf_tag[64][128];
uint8_t pf_prim;
uint8_t (*pf_matOf)(const uint8_t *, uint8_t);
const uint8_t *(*pf_bmpSwap)(const uint8_t *);
int16_t pf_drawX, pf_drawY;
const uint8_t *pf_pgmLast, *pf_pgmMin;
uint8_t (*pf_directMat)(const uint8_t *, const uint8_t *);
void pf_directFinish();
static uint8_t directSnap[1024];
static const uint8_t *directBuf, *directLast;
void pf_directStart(const uint8_t *buf) {
  pf_directFinish();
  memcpy(directSnap, buf, sizeof directSnap);
  directBuf = buf; directLast = pf_pgmLast; pf_pgmMin = (const uint8_t *)UINTPTR_MAX;
}
void pf_directFinish() {
  if (!directBuf) return;
  const uint8_t *buf = directBuf; directBuf = NULL;
  uint8_t m = pf_directMat(directLast, pf_pgmMin);
  if (!m) return;
  for (int i = 0; i < 1024; i++) {
    uint8_t lit = buf[i] & ~directSnap[i];
    if (lit) for (int b = 0; b < 8; b++) if (lit & (1 << b)) pf_tag[(i >> 7) * 8 + b][i & 127] = m;
  }
}
static const uint8_t (*matRGB)[3];
static int nMats;
static uint32_t matBG = 0x0A0A12;
static void (*colorFixup)();
void pf_set_colors(const uint8_t (*rgb)[3], int count, const uint8_t *bg, void (*fixup)()) {
  matRGB = rgb; nMats = count; colorFixup = fixup;
  if (bg) matBG = (uint32_t)bg[0] << 16 | bg[1] << 8 | bg[2];
}
static const uint8_t (*regBG)[3];
static const uint8_t *regFlag;
void pf_set_regions(const uint8_t (*bg)[3], const uint8_t *isRegion) { regBG = bg; regFlag = isRegion; }
static int nextTheme(int t) { t = (t + 1) % nThemes; if (t == COLOUR && !nMats) t++; return t; }

static struct Settings { int theme, grid, speaker, mute, fullscreen; } cfg = { 1, 1, 0, 0, 0 };   // starts in colour

// test hooks (no window needed): PCG_FAST=1 runs without waiting, PCG_FRAMES=n stops after n frames,
// PCG_SCRIPT=file holds "frame buttons" lines, PCG_SHOTS=f1,f2 saves those frames as shot_<f>.pgm,
// PCG_RAW=file writes the sound (signed 16-bit, 15686 Hz mono)
static bool fast;
static long frameNo, stopAt = -1;
static long frameNo_() { return frameNo; }   // tests (PCG_FAST): time follows the frames
static FILE *rawOut;
static double rawAcc;
static struct { long frame; uint8_t b; } script[4096];
static int nScript, scriptPos;
static uint8_t scriptButtons;
static char shots[512];

// ---------------------------------------------------------------- files
static void path(char *out, size_t n, const char *file) { snprintf(out, n, "%s%s", prefDir, file); }

static void loadSettings() {
  char p[1100]; path(p, sizeof p, "settings.txt");
  FILE *f = fopen(p, "r"); if (!f) return;
  char k[32]; int v;
  while (fscanf(f, "%31s %d", k, &v) == 2) {
    if (!strcmp(k, "theme")) cfg.theme = v % nThemes;
    else if (!strcmp(k, "grid")) cfg.grid = v;
    else if (!strcmp(k, "speaker")) cfg.speaker = v;
    else if (!strcmp(k, "mute")) cfg.mute = v;
    else if (!strcmp(k, "fullscreen")) cfg.fullscreen = v;
  }
  fclose(f);
}
static void saveSettings() {
  if (fast) return;
  char p[1100]; path(p, sizeof p, "settings.txt");
  FILE *f = fopen(p, "w"); if (!f) return;
  fprintf(f, "theme %d\ngrid %d\nspeaker %d\nmute %d\nfullscreen %d\n", cfg.theme, cfg.grid, cfg.speaker, cfg.mute, cfg.fullscreen);
  fclose(f);
}
static void eepromLoad() {
  if (eepromLoaded) return;
  eepromLoaded = true;
  memset(eeprom, 0xFF, sizeof eeprom);                 // a new Arduboy: every byte 0xFF
  if (fast) return;
  char p[1100]; path(p, sizeof p, "eeprom.bin");
  FILE *f = fopen(p, "rb"); if (f) { fread(eeprom, 1, sizeof eeprom, f); fclose(f); }
}
static void eepromSave() {
  if (!eepromDirty || fast) return;
  eepromDirty = false;
  char p[1100]; path(p, sizeof p, "eeprom.bin");
  FILE *f = fopen(p, "wb"); if (f) { fwrite(eeprom, 1, sizeof eeprom, f); fclose(f); }
}
uint8_t pf_eeprom_read(int a) { eepromLoad(); return a >= 0 && a < 1024 ? eeprom[a] : 0xFF; }
void pf_eeprom_write(int a, uint8_t v) { eepromLoad(); if (a >= 0 && a < 1024 && eeprom[a] != v) { eeprom[a] = v; eepromDirty = true; } }
bool pf_audio_enabled() { return audioOn; }
void pf_audio_set(bool on) { audioOn = on; }

// ---------------------------------------------------------------- sound
void pf_add_synth(pf_synth s) { if (nSynths < 4) synths[nSynths++] = s; }

static float lp, hpIn, hpOut;
static void renderSound(int16_t *out, int n) {
  static int16_t tmp[1024];
  memset(out, 0, n * sizeof *out);
  for (int s = 0; s < nSynths; s++) {
    synths[s](tmp, n);
    for (int i = 0; i < n; i++) { int v = out[i] + tmp[i]; out[i] = v > 32767 ? 32767 : v < -32768 ? -32768 : v; }
  }
  for (int i = 0; i < n; i++) {
    float x = out[i];
    if (cfg.speaker) {                                 // the Arduboy's little piezo: no bass, soft top
      lp += 0.55f * (x - lp);
      hpOut = 0.97f * (hpOut + lp - hpIn); hpIn = lp;
      x = hpOut * 1.3f;
    }
    if (cfg.mute) x = 0;
    out[i] = (int16_t)(x > 32767 ? 32767 : x < -32768 ? -32768 : x);
  }
}
static int curRate = 60;
static void feedAudio() {
  int16_t buf[512];
  if (fast) {                                          // tests: exactly one frame of sound per frame
    rawAcc += (double)PF_RATE / curRate;
    while (rawAcc >= 1) { int n = rawAcc > 512 ? 512 : (int)rawAcc; renderSound(buf, n); if (rawOut) fwrite(buf, 2, n, rawOut); rawAcc -= n; }
    return;
  }
  if (!adev) return;
  const Uint32 target = PF_RATE * 2 * 70 / 1000;      // keep about 70 ms queued (bytes)
  while (SDL_GetQueuedAudioSize(adev) < target) { renderSound(buf, 256); SDL_QueueAudio(adev, buf, 256 * 2); }
}

// ---------------------------------------------------------------- screen
static uint8_t lastBuf[1024], lastTag[64][128];
static const int CELL = 5;                             // each Arduboy pixel is 5x5 texels (the grid needs room)
static void setTitle() {
  char t[200]; snprintf(t, sizeof t, "%s  -  TEAM a.r.g.  (F1 %s)", PCG_TITLE, themes[cfg.theme].name);
  if (win) SDL_SetWindowTitle(win, t);
}
static void applyFullscreen() { if (win) SDL_SetWindowFullscreen(win, cfg.fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0); SDL_ShowCursor(cfg.fullscreen ? 0 : 1); }

static uint32_t mixc(uint32_t a, uint32_t b, int t) {   // t/256 of the way from a to b
  uint32_t r = 0;
  for (int s = 0; s < 24; s += 8) { int x = (a >> s) & 255, y = (b >> s) & 255; r |= (uint32_t)(x + (y - x) * t / 256) << s; }
  return r;
}
static void saveShot(const uint8_t *buf) {
  char name[64]; snprintf(name, sizeof name, "shot_%ld.pgm", frameNo);
  FILE *f = fopen(name, "wb"); if (!f) return;
  fprintf(f, "P5 128 64 255\n");
  for (int y = 0; y < 64; y++) for (int x = 0; x < 128; x++) fputc((buf[(y >> 3) * 128 + x] >> (y & 7)) & 1 ? 255 : 0, f);
  fclose(f);
  snprintf(name, sizeof name, "shot_%ld.tag", frameNo);    // what drew each lit pixel (colour mode)
  if ((f = fopen(name, "wb"))) {
    for (int y = 0; y < 64; y++) for (int x = 0; x < 128; x++) fputc((buf[(y >> 3) * 128 + x] >> (y & 7)) & 1 ? lastTag[y][x] : (lastTag[y][x] && regFlag && regFlag[lastTag[y][x]] ? lastTag[y][x] : 0), f);
    fclose(f);
  }
}
void pf_display(const uint8_t *buf) {
  if (pf_directMat) pf_directFinish();
  if (colorFixup) colorFixup();
  memcpy(lastBuf, buf, sizeof lastBuf);
  memcpy(lastTag, pf_tag, sizeof lastTag);
  memset(pf_tag, 0, sizeof pf_tag);                     // the next frame tags its pictures again
  if (shots[0]) { char key[32]; snprintf(key, sizeof key, ",%ld,", frameNo); if (strstr(shots, key)) saveShot(buf); }
  if (!tex) return;
  void *pix; int pitch;
  if (SDL_LockTexture(tex, NULL, &pix, &pitch)) return;
  const Theme &th = themes[cfg.theme];
  uint32_t on = 0xFF000000 | th.fg, off = 0xFF000000 | th.bg;
  uint32_t onEdge = 0xFF000000 | mixc(th.fg, th.bg, 110), offEdge = 0xFF000000 | mixc(th.bg, th.fg, 14);
  bool colour = cfg.theme == COLOUR && nMats;
  if (colour) { off = 0xFF000000 | matBG; offEdge = 0xFF000000 | mixc(matBG, 0xFFFFFF, 10); }
  for (int y = 0; y < 64; y++) {
    for (int ty = 0; ty < CELL; ty++) {
      uint32_t *row = (uint32_t *)((uint8_t *)pix + (y * CELL + ty) * pitch);
      for (int x = 0; x < 128; x++) {
        bool lit = (buf[(y >> 3) * 128 + x] >> (y & 7)) & 1;
        if (colour) {
          uint8_t t = lastTag[y][x]; if (t >= nMats) t = 0;
          if (lit) {
            uint32_t c = (uint32_t)matRGB[t][0] << 16 | matRGB[t][1] << 8 | matRGB[t][2];
            on = 0xFF000000 | c; onEdge = 0xFF000000 | mixc(c, matBG, 110);
          } else if (regFlag && regFlag[t]) {
            uint32_t c = (uint32_t)regBG[t][0] << 16 | regBG[t][1] << 8 | regBG[t][2];
            off = 0xFF000000 | c; offEdge = 0xFF000000 | mixc(c, 0xFFFFFF, 10);
          } else { off = 0xFF000000 | matBG; offEdge = 0xFF000000 | mixc(matBG, 0xFFFFFF, 10); }
        }
        for (int tx = 0; tx < CELL; tx++) {
          bool edge = cfg.grid && (tx == CELL - 1 || ty == CELL - 1);
          *row++ = lit ? (edge ? onEdge : on) : (edge ? offEdge : off);
        }
      }
    }
  }
  SDL_UnlockTexture(tex);
  SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
  SDL_RenderClear(ren);
  SDL_RenderCopy(ren, tex, NULL, NULL);
  SDL_RenderPresent(ren);
}

static void redisplay() { uint8_t b[1024]; memcpy(b, lastBuf, sizeof b); memcpy(pf_tag, lastTag, sizeof pf_tag); pf_display(b); }

// ---------------------------------------------------------------- input
static void openPad() {
  if (pad) return;
  for (int i = 0; i < SDL_NumJoysticks(); i++) if (SDL_IsGameController(i) && (pad = SDL_GameControllerOpen(i))) break;
}
static bool menuWanted;                                // Esc: the start menu (the game waits)
static void handleEvents() {
  SDL_Event e;
  while (SDL_PollEvent(&e)) {
    if (e.type == SDL_QUIT) pf_quit();
    else if (e.type == SDL_CONTROLLERDEVICEADDED) openPad();
    else if (e.type == SDL_CONTROLLERDEVICEREMOVED) { if (pad) SDL_GameControllerClose(pad); pad = NULL; openPad(); }
    else if (e.type == SDL_KEYDOWN && !e.key.repeat) {
      SDL_Scancode k = e.key.keysym.scancode;
      bool alt = (e.key.keysym.mod & KMOD_ALT) != 0;
      if (k == SDL_SCANCODE_ESCAPE) menuWanted = true;
      else if (k == SDL_SCANCODE_F11 || (alt && k == SDL_SCANCODE_RETURN)) { cfg.fullscreen ^= 1; applyFullscreen(); saveSettings(); }
      else if (k == SDL_SCANCODE_F1) { cfg.theme = nextTheme(cfg.theme); setTitle(); saveSettings(); redisplay(); }
      else if (k == SDL_SCANCODE_F2) { cfg.grid ^= 1; saveSettings(); redisplay(); }
      else if (k == SDL_SCANCODE_F3) { cfg.speaker ^= 1; saveSettings(); }
      else if (k == SDL_SCANCODE_M) { cfg.mute ^= 1; saveSettings(); }
    }
  }
}
uint8_t pf_buttons() {
  if (fast) return scriptButtons;
  const Uint8 *k = SDL_GetKeyboardState(NULL);
  bool alt = k[SDL_SCANCODE_LALT] || k[SDL_SCANCODE_RALT];
  uint8_t b = 0;
  if (k[SDL_SCANCODE_UP] || k[SDL_SCANCODE_W]) b |= 0x80;
  if (k[SDL_SCANCODE_DOWN] || k[SDL_SCANCODE_S]) b |= 0x10;
  if (k[SDL_SCANCODE_LEFT] || k[SDL_SCANCODE_A]) b |= 0x20;
  if (k[SDL_SCANCODE_RIGHT] || k[SDL_SCANCODE_D]) b |= 0x40;
  if (k[SDL_SCANCODE_Z] || k[SDL_SCANCODE_J] || k[SDL_SCANCODE_SPACE]) b |= 0x08;
  if (k[SDL_SCANCODE_X] || k[SDL_SCANCODE_K] || (k[SDL_SCANCODE_RETURN] && !alt)) b |= 0x04;
  if (pad) {
    if (SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_DPAD_UP)) b |= 0x80;
    if (SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_DPAD_DOWN)) b |= 0x10;
    if (SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_DPAD_LEFT)) b |= 0x20;
    if (SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_DPAD_RIGHT)) b |= 0x40;
    if (SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_A) || SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_X)) b |= 0x08;
    if (SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_B) || SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_Y)) b |= 0x04;
    int ax = SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_LEFTX), ay = SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_LEFTY);
    if (ax < -16000) b |= 0x20;
    if (ax > 16000) b |= 0x40;
    if (ay < -16000) b |= 0x80;
    if (ay > 16000) b |= 0x10;
  }
  return b;
}

// ---------------------------------------------------------------- time
static Uint64 t0, nextTick;

// ---------------------------------------------------------------- start menu
// Shown in the window before the game, and when Esc is pressed during the game (the game waits).
static bool inGame;
static void textAt(uint32_t *pix, int pitch, int x, int y, const char *s, int sc, uint32_t col) {
  int g = cfg.grid && sc > 1 ? sc - 1 : sc;           // with the pixel grid, the letters show their pixels too
  for (; *s; s++, x += 6 * sc) {
    int c = *s; if (c >= 'a' && c <= 'z') c -= 32;
    if (c < 32 || c > 90) continue;
    for (int r = 0; r < 7; r++) for (int b = 0; b < 5; b++)
      if (FONT5x7[c - 32][r] & (16 >> b))
        for (int dy = 0; dy < g; dy++) {
          int yy = y + r * sc + dy; if (yy < 0 || yy >= 64 * CELL) continue;
          uint32_t *p = (uint32_t *)((uint8_t *)pix + yy * pitch);
          for (int dx = 0; dx < g; dx++) { int xx = x + b * sc + dx; if (xx >= 0 && xx < 128 * CELL) p[xx] = col; }
        }
  }
}
static int textW(const char *s, int sc) { return (int)strlen(s) * 6 * sc - sc; }
static void textC(uint32_t *pix, int pitch, int y, const char *s, int sc, uint32_t col) { textAt(pix, pitch, (128 * CELL - textW(s, sc)) / 2, y, s, sc, col); }
static void boxAt(uint32_t *pix, int pitch, int x0, int y0, int x1, int y1, uint32_t col) {
  for (int y = y0; y <= y1; y++) {
    uint32_t *p = (uint32_t *)((uint8_t *)pix + y * pitch);
    for (int x = x0; x <= x1; x++) if (y - y0 < 2 || y1 - y < 2 || x - x0 < 2 || x1 - x < 2) p[x] = col;
  }
}
enum { MI_START, MI_COLOURS, MI_GRID, MI_SOUND, MI_FULL, MI_KEYS, MI_QUIT, MI_COUNT };

static uint32_t menuBuf[64 * CELL][128 * CELL];
static void drawMenu(int sel, bool keys) {
  uint32_t *pix = &menuBuf[0][0]; int pitch = 128 * CELL * 4;
  const Theme &th = themes[cfg.theme];
  bool colour = cfg.theme == COLOUR && nMats;
  uint32_t bg = colour ? matBG : th.bg, fg = colour ? 0xEBEBF5 : th.fg, acc = colour ? 0x7CFFB2 : th.fg;
  uint32_t dim = mixc(fg, bg, 120);
  bg |= 0xFF000000; fg |= 0xFF000000; acc |= 0xFF000000; dim |= 0xFF000000;
  for (int y = 0; y < 64 * CELL; y++) { uint32_t *p = (uint32_t *)((uint8_t *)pix + y * pitch); for (int x = 0; x < 128 * CELL; x++) p[x] = bg; }
  char title[64]; snprintf(title, sizeof title, "%s", PCG_TITLE);
  int ts = 5; while (ts > 2 && textW(title, ts) > 600) ts--;
  textC(pix, pitch, 14, title, ts, acc);
  textC(pix, pitch, 56, "TEAM A.R.G.", 2, dim);
  if (keys) {
    static const char *L[][2] = {
      { "MOVE", "ARROWS  W A S D" }, { "A BUTTON", "Z  J  SPACE" }, { "B BUTTON", "X  K  ENTER" },
      { "GAMEPAD", "D-PAD   A X: A   B Y: B" }, { "COLOURS", "F1" }, { "PIXEL GRID", "F2" },
      { "SOUND", "F3   M MUTE" }, { "FULLSCREEN", "F11  ALT+ENTER" }, { "MENU", "ESC" } };
    for (int i = 0; i < 9; i++) { textAt(pix, pitch, 70, 88 + i * 21, L[i][0], 2, dim); textAt(pix, pitch, 250, 88 + i * 21, L[i][1], 2, fg); }
    textC(pix, pitch, 292, "PRESS A BUTTON TO GO BACK", 1, dim);
  } else {
    const char *soundName = cfg.mute ? "OFF" : cfg.speaker ? "SPEAKER" : "CLEAN";
    char themeName[32]; snprintf(themeName, sizeof themeName, "%s", th.name);
    const char *items[MI_COUNT][2] = {
      { inGame ? "CONTINUE" : "START GAME", "" }, { "COLOURS", themeName }, { "PIXEL GRID", cfg.grid ? "ON" : "OFF" },
      { "SOUND", soundName }, { "FULLSCREEN", cfg.fullscreen ? "ON" : "OFF" }, { "CONTROLS", "" }, { "QUIT", "" } };
    for (int i = 0; i < MI_COUNT; i++) {
      int y = 88 + i * 27;
      uint32_t c = i == sel ? acc : fg;
      if (i == sel) { boxAt(pix, pitch, 96, y - 6, 544, y + 25, acc); textAt(pix, pitch, 108, y, ">", 3, acc); }
      textAt(pix, pitch, 132, y, items[i][0], 3, c);
      if (items[i][1][0]) {
        const char *v = items[i][1]; int vs = textW(v, 3) > 260 ? 2 : 3;
        textAt(pix, pitch, 532 - textW(v, vs), y + (3 - vs) * 4, v, vs, c);
      }
    }
    textC(pix, pitch, 294, inGame ? "UP DOWN CHOOSE   LEFT RIGHT CHANGE   ESC CONTINUE" : "UP DOWN CHOOSE   LEFT RIGHT CHANGE   A START", 1, dim);
  }
  if (!tex) return;
  SDL_UpdateTexture(tex, NULL, menuBuf, pitch);
  SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
  SDL_RenderClear(ren);
  SDL_RenderCopy(ren, tex, NULL, NULL);
  SDL_RenderPresent(ren);
}

static void menuShot(const char *name) {           // test: the menu as a picture
  FILE *f = fopen(name, "wb"); if (!f) return;
  fprintf(f, "P6 640 320 255\n");
  for (int y = 0; y < 320; y++) for (int x = 0; x < 640; x++) { uint32_t c = menuBuf[y][x]; fputc(c >> 16 & 255, f); fputc(c >> 8 & 255, f); fputc(c & 255, f); }
  fclose(f);
}
static void runMenu() {
  if (getenv("PCG_MENUSHOT")) { drawMenu(1, false); menuShot("menu_main.ppm"); drawMenu(0, true); menuShot("menu_keys.ppm"); }
  if (fast || !win) return;
  static int sel = 0;
  bool keys = false, leaving = false;
  uint8_t prev = 0xFF;                                 // a button held when the menu opens does nothing
  menuWanted = false;
  if (adev) SDL_ClearQueuedAudio(adev);                // the game waits: silence
  for (;;) {
    handleEvents();
    uint8_t b = pf_buttons(), hit = b & ~prev; prev = b;
    if (leaving) { if (!b) break; SDL_Delay(10); continue; }   // wait for the buttons to be let go
    if (menuWanted) {                                  // Esc in the menu
      menuWanted = false;
      if (keys) keys = false; else if (inGame) leaving = true; else pf_quit();
    }
    if (keys) { if (hit) keys = false; }
    else if (hit) {
      int step = (hit & 0x40) ? 1 : (hit & 0x20) ? -1 : 0;
      if (hit & 0x80) sel = (sel + MI_COUNT - 1) % MI_COUNT;
      if (hit & 0x10) sel = (sel + 1) % MI_COUNT;
      bool go = (hit & 0x0C) != 0;
      if (sel == MI_COLOURS && (step || go)) {
        if (step < 0) { int t = cfg.theme; do t = (t + nThemes - 1) % nThemes; while (t == COLOUR && !nMats); cfg.theme = t; }
        else cfg.theme = nextTheme(cfg.theme);
        setTitle(); saveSettings();
      }
      if (sel == MI_GRID && (step || go)) { cfg.grid ^= 1; saveSettings(); }
      if (sel == MI_SOUND && (step || go)) {           // clean -> speaker -> off
        int m = cfg.mute ? 2 : cfg.speaker ? 1 : 0; m = (m + (step < 0 ? 2 : 1)) % 3;
        cfg.mute = m == 2; cfg.speaker = m == 1; saveSettings();
      }
      if (sel == MI_FULL && (step || go)) { cfg.fullscreen ^= 1; applyFullscreen(); saveSettings(); }
      if (go && sel == MI_KEYS) keys = true;
      if (go && sel == MI_QUIT) pf_quit();
      if (go && sel == MI_START) leaving = true;
    }
    drawMenu(sel, keys);
    SDL_Delay(16);
  }
  inGame = true;
  nextTick = 0;
}

uint32_t millis() { if (fast) return (uint32_t)(frameNo_() * 1000 / 60); return (uint32_t)((SDL_GetPerformanceCounter() - t0) * 1000 / SDL_GetPerformanceFrequency()); }
uint32_t micros() { if (fast) return (uint32_t)(frameNo_() * 1000000 / 60); return (uint32_t)((SDL_GetPerformanceCounter() - t0) * 1000000 / SDL_GetPerformanceFrequency()); }
void delay(uint32_t ms) { if (!fast) SDL_Delay(ms); }

void pf_frame_wait(uint8_t rate) {
  frameNo++;
  curRate = rate ? rate : 60;
  if (stopAt >= 0 && frameNo > stopAt) pf_quit();
  if (fast) {
    while (scriptPos < nScript && script[scriptPos].frame <= frameNo) scriptButtons = script[scriptPos++].b;
    feedAudio();
    return;
  }
  handleEvents();
  if (menuWanted) { runMenu(); redisplay(); }
  Uint64 freq = SDL_GetPerformanceFrequency(), period = freq / (rate ? rate : 60), now = SDL_GetPerformanceCounter();
  if (!nextTick || now > nextTick + freq / 10) nextTick = now;     // first frame, or far behind: start again
  while ((now = SDL_GetPerformanceCounter()) < nextTick) {
    Uint64 left = (nextTick - now) * 1000 / freq;
    if (left > 2) SDL_Delay((Uint32)(left - 1));
    feedAudio();
  }
  nextTick += period;
  feedAudio();
  static Uint32 lastSave; if (eepromDirty && SDL_GetTicks() - lastSave > 1000) { lastSave = SDL_GetTicks(); eepromSave(); }
}

void pf_quit() {
  eepromSave();
  if (rawOut) fclose(rawOut);
  if (adev) SDL_CloseAudioDevice(adev);
  SDL_Quit();
  exit(0);
}

// ---------------------------------------------------------------- start
int main(int argc, char **argv) {
  (void)argc; (void)argv;
  const char *e;
  fast = (e = getenv("PCG_FAST")) && *e == '1';
  if ((e = getenv("PCG_FRAMES"))) stopAt = atol(e);
  if ((e = getenv("PCG_SHOTS"))) snprintf(shots, sizeof shots, ",%s,", e);
  if ((e = getenv("PCG_RAW"))) rawOut = fopen(e, "wb");
  if ((e = getenv("PCG_SCRIPT"))) {
    FILE *f = fopen(e, "r"); long fr; unsigned b;
    if (f) { while (nScript < 4096 && fscanf(f, "%ld %x", &fr, &b) == 2) { script[nScript].frame = fr; script[nScript++].b = (uint8_t)b; } fclose(f); }
  }

  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER | SDL_INIT_TIMER) < 0 && !fast) {
    fprintf(stderr, "SDL_Init: %s\n", SDL_GetError()); return 1;
  }
  t0 = SDL_GetPerformanceCounter();
  char *pd = fast ? NULL : SDL_GetPrefPath("TEAMarg", PCG_NAME);
  if (pd) { snprintf(prefDir, sizeof prefDir, "%s", pd); SDL_free(pd); }
  loadSettings();
  if (cfg.theme == COLOUR && !nMats) cfg.theme = 0;     // a game without colours
  if (fast) cfg.mute = 0;

  if (!fast) {
    SDL_DisplayMode dm; int scale = 8;
    if (SDL_GetDesktopDisplayMode(0, &dm) == 0) { while (scale > 2 && (128 * scale > dm.w * 9 / 10 || 64 * scale > dm.h * 8 / 10)) scale--; }
    win = SDL_CreateWindow(PCG_TITLE, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 128 * scale, 64 * scale, SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!win) { fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError()); return 1; }
    ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);
    if (!ren) ren = SDL_CreateRenderer(win, -1, 0);
    SDL_RenderSetLogicalSize(ren, 128 * CELL, 64 * CELL);
    tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 128 * CELL, 64 * CELL);
    setTitle();
    applyFullscreen();
    openPad();

    SDL_AudioSpec want, have;
    memset(&want, 0, sizeof want);
    want.freq = PF_RATE; want.format = AUDIO_S16SYS; want.channels = 1; want.samples = 512;
    adev = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);  // SDL converts 15686 Hz to what the sound card wants
    if (adev) SDL_PauseAudioDevice(adev, 0);
    else fprintf(stderr, "no sound: %s\n", SDL_GetError());
    printf("%s - TEAM a.r.g.\n"
           "  move: arrows / WASD   A: Z J Space   B: X K Enter   (or a gamepad)\n"
           "  F1 colours   F2 pixel grid   F3 speaker sound   M mute   F11 fullscreen   Esc menu\n", PCG_TITLE);
  }

  eepromLoad();
  uint8_t a = eeprom[2];                               // Arduboy2: the sound setting lives in EEPROM byte 2
  audioOn = (a & 0x80) != 0;                           // 0xFF (new) or 0xAA = on
  runMenu();                                           // the start menu, then the game
  setup();
  for (;;) loop();
}
