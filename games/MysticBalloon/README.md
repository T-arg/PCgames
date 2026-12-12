# Mystic Balloon

A platformer: jump, float with your balloon and suck up the enemies to find the key and the exit.

Original Arduboy game: https://t-arg.github.io/ID-34-Mystic-Balloon/
Made by TEAM a.r.g. MIT license.

`src/` is the Arduboy source, unchanged. `colors.h` gives every picture its colour for the colour mode
(made with `tools/gen_colors.py` from the OpenWrt edition, plus a hook for the title picture that is unpacked straight
into the screen); `pc.cpp` puts the two together.

| Arduboy | |
|---|---|
| arrows | walk |
| B | jump (hold: balloon) |
| A | suck |
| A + down | pause |

Keyboard: arrows or WASD, A = Z / J / Space, B = X / K / Enter. Gamepads work too.
F1 colours (2nd = colour mode) · F2 pixel grid · F3 speaker sound · M mute · F11 fullscreen · Esc menu.

PC edition: the intro spells TEAMarg instead of ARDUBOY.
