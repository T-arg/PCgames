#ifndef PF_H
#define PF_H
// The PC platform: what the Arduboy hardware did, done with SDL2 (pf_sdl.cpp).
#include <stdint.h>
#define PF_RATE 15686                         // samples per second: the Arduboy sound interrupt rate
typedef void (*pf_synth)(int16_t *out, int n);
void pf_add_synth(pf_synth s);                // a sound source (ATMlib, tones...), mixed together
uint8_t pf_buttons();                         // Arduboy button bits
void pf_frame_wait(uint8_t rate);             // wait for the next frame, keep the sound card fed
void pf_display(const uint8_t *buf);          // show the 128x64 screen buffer
uint8_t pf_eeprom_read(int a);
void pf_eeprom_write(int a, uint8_t v);
bool pf_audio_enabled();                      // the game's sound setting (EEPROM, like the Arduboy)
void pf_audio_set(bool on);
void pf_quit();
// colour mode (optional, from the game's colors.h): a colour per material, the background,
// and a hook that runs before each frame is shown (to colour pixels the game drew straight into the buffer)
// regions (optional): materials whose unlit pixels get a colour of their own (ground, water...), and the fixup
// may tag unlit pixels too
void pf_set_regions(const uint8_t (*bg)[3], const uint8_t *isRegion);
void pf_set_colors(const uint8_t (*rgb)[3], int count, const uint8_t *background, void (*fixup)());
#endif
