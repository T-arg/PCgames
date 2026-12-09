# Sirene

A shooter under the sea: the mermaid fights fish, octopuses, sharks and pirates with her trident and magic.

Original Arduboy game: https://t-arg.github.io/ID-42-Sirene/
Made by TEAM a.r.g. MIT license.

`src/` is the Arduboy source, unchanged. `colors.h` gives every picture its colour for the colour mode
(made with `tools/gen_colors.py` from the OpenWrt edition); `pc.cpp` puts the two together.

| Arduboy | |
|---|---|
| arrows | swim |
| B | shoot (hold: magic) |
| A | pause |

Keyboard: arrows or WASD, A = Z / J / Space, B = X / K / Enter. Gamepads work too.
F1 colours (2nd = colour mode) · F2 pixel grid · F3 speaker sound · M mute · F11 fullscreen · Esc menu.

PC edition: the intro spells TEAMarg instead of ARDUBOY.
