// The Arduboy's Timer 4 interrupt in C: mixes the 4 ATMlib channels exactly like the AVR assembler does,
// at the real rate (16 MHz / 510 / 2 = 15686 Hz), and calls the play routine every 'cia' samples.
// 8-bit result, the same wrap-around as on the Arduboy. The platform pulls samples with pf_add_synth().
#include "../../platform/pf.h"

static void atm_render(int16_t *out, int n)
{
  for (int i = 0; i < n; i++) {
    // noise: the 16-bit LFSR in osc[3].freq
    uint16_t r = osc[3].freq; uint8_t r0 = r & 0xff, r1 = r >> 8;
    uint16_t t = (uint16_t)r0 + r0; uint8_t c = t >> 8; r0 = (uint8_t)t; r1 = (uint8_t)(r1 + r1 + c);
    if (r1 & 0x80) r0 ^= 1;
    if (r1 & 0x40) r0 ^= 1;
    osc[3].freq = r0 | (r1 << 8);
    uint8_t acc = 0;
    for (int k = 0; k < 3; k++) osc[k].phase += osc[k].freq;
    { uint8_t p = osc[0].phase >> 8; uint8_t q = (uint8_t)(p << 1) & p; int8_t v = osc[0].vol; acc += (q & 0x80) ? -v : v; }  // 25% pulse
    { uint8_t p = osc[1].phase >> 8; int8_t v = osc[1].vol; acc += (p & 0x80) ? -v : v; }                                    // square
    { int8_t p = (int8_t)((osc[2].phase >> 8) - 128); int16_t m = (int16_t)p * (int8_t)osc[2].vol; acc += (uint8_t)(m >> 8); } // saw
    { int8_t v = osc[3].vol; acc += (r1 & 0x80) ? -v : v; }                                                                  // noise
    out[i] = (int16_t)(((int)(uint8_t)(acc + pcm) - 128) << 7);
    if (ATM__TIMSK_v & ATM__TOIE) { if (--cia_count == 0) { cia_count = cia; ATM_playroutine(); } }
  }
}
static struct ATMregister { ATMregister() { pf_add_synth(atm_render); } } atm_register_;
