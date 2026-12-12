# Escaper Droid

An isometric puzzle game: guide the little droid out of every room. Push boxes, dodge spikes and enemies, and find the exit.

Original Arduboy game: https://t-arg.github.io/ID-20-Escaper-Droid/
Made by TEAM a.r.g. MIT license.

`src/` is the Arduboy source, unchanged. `colors.h` gives every picture its colour for the colour mode
(made with `tools/gen_colors.py` from the OpenWrt edition; the mirrored pictures that `drawFlip()` draws straight into
the screen are coloured through `pf_directMat`); `pc.cpp` puts the two together.

| Arduboy | |
|---|---|
| arrows | walk |
| B | act / select |
| A | pause |

Keyboard: arrows or WASD, A = Z / J / Space, B = X / K / Enter. Gamepads work too.
F1 colours (2nd = colour mode) · F2 pixel grid · F3 speaker sound · M mute · F11 fullscreen · Esc menu.

PC edition: the intro spells TEAMarg instead of ARDUBOY.
