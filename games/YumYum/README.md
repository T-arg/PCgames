# YUM YUM

A maze chase up an endless isometric maze: eat the dots, run from the ghosts, and grab the big balls, springs and bombs.

Original Arduboy game: https://t-arg.github.io/ID-22-YUM-YUM/
Made by TEAM a.r.g. MIT license.

`src/` is the Arduboy source, unchanged. `colors.h` gives every picture its colour for the colour mode
(made with `tools/gen_colors.py` from the OpenWrt edition, plus a hook for what the game draws straight into the screen);
`pc.cpp` puts the two together.

| Arduboy | |
|---|---|
| arrows | walk |
| B | use the spring or bomb |
| A | pause |

Keyboard: arrows or WASD, A = Z / J / Space, B = X / K / Enter. Gamepads work too.
F1 colours (2nd = colour mode) · F2 pixel grid · F3 speaker sound · M mute · F11 fullscreen · Esc menu.

PC edition: the intro spells TEAMarg instead of ARDUBOY.
