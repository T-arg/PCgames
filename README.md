# PCgames

TEAM a.r.g. Arduboy games for **Raspberry Pi, Linux, macOS and Windows**, with their original music and sound effects.

Website: https://t-arg.github.io/PCgames/

| Game | Original Arduboy game |
|---|---|
| [Blob Attack](games/BlobAttack) | https://t-arg.github.io/ID-28-Blob-Attack/ |
| [Chicken Cross](games/ChickenCross) | https://t-arg.github.io/ID-39-Why-Did-The-Chicken-Cross-The-Road/ |
| [Trolly Fish](games/TrollyFish) | https://t-arg.github.io/ID-36-Trolly-Fish/ |
| [Sirene](games/Sirene) | https://t-arg.github.io/ID-42-Sirene/ |
| [YUM YUM](games/YumYum) | https://t-arg.github.io/ID-22-YUM-YUM/ |
| [BEGEMMED](games/Begemmed) | https://t-arg.github.io/ID-30-BEGEMMED/ |
| [VIRUS LQP-79](games/VirusLQP79) | https://t-arg.github.io/ID-40-VIRUS-LQP-79/ |
| [Escaper Droid](games/EscaperDroid) | https://t-arg.github.io/ID-20-Escaper-Droid/ |
| [Mystic Balloon](games/MysticBalloon) | https://t-arg.github.io/ID-34-Mystic-Balloon/ |

More games follow, one by one.

## Download

Ready-made games are on the [releases page](https://github.com/T-arg/PCgames/releases/latest):
`<Game>-windows-x64.zip`, `<Game>-macos.zip`, `<Game>-linux-x64.zip`, `<Game>-raspberrypi-arm64.zip`.

- **Windows:** unzip and run the `.exe`.
- **macOS:** unzip to get `Blob Attack.app`, then right-click it and choose **Open** the first time (the game is not signed by Apple).
- **Linux / Raspberry Pi (64-bit OS):** `sudo apt install libsdl2-2.0-0`, unzip, run `./BlobAttack`.
  On a Pi without a desktop it runs straight on the screen too.

## Controls

| | Keyboard | Gamepad |
|---|---|---|
| Move | arrows or W A S D | d-pad or left stick |
| A | Z, J or Space | A or X |
| B | X, K or Enter | B or Y |

| Key | |
|---|---|
| F1 | colour theme: OLED white, **colour** (every picture its own colour, like the OpenWrt COLOR view), amber, green, ice blue, pocket LCD |
| F2 | pixel grid on/off |
| F3 | sound: clean or Arduboy speaker |
| M | mute |
| F11 or Alt+Enter | fullscreen |
| Esc | menu (the game waits); QUIT is in the menu |

Before the game starts there is a menu: colours, pixel grid, sound, fullscreen, controls. Esc opens it again during the game.

High scores and settings are saved like on the Arduboy (its EEPROM becomes a small file in your user folder).

## Build it yourself

You need a C++ compiler, `make` and SDL2.

| System | Install | Build |
|---|---|---|
| Raspberry Pi OS / Debian / Ubuntu | `sudo apt install build-essential libsdl2-dev` | `make` |
| macOS | `xcode-select --install` and `brew install sdl2` | `make` |
| Windows | [MSYS2](https://www.msys2.org), then in the MINGW64 shell: `pacman -S make mingw-w64-x86_64-gcc mingw-w64-x86_64-SDL2` | `make` |

The games end up in `build/`; on a Mac also as `build/Blob Attack.app` (double-click, no Terminal window). `make BlobAttack` builds one game.

## How it works

```
platform/   the Arduboy, done with SDL2: Arduboy2 library, Sprites, EEPROM, buttons, screen, timing
sound/atm/  ATMlib: the real T-arg play routine, plus the Arduboy's sound interrupt written in C
games/      one folder per game, with the original Arduboy source in src/
```

The game sources are the Arduboy sketches **unchanged**. The sound is not an imitation: the real ATMlib
play routine runs, and the Arduboy's 4-channel mixer is emulated sample by sample at its own rate
(15686 Hz), so music and effects sound like the real thing.

Adding a game: copy its sketch folder to `games/<Name>/src/`, add a `pc.cpp`, make `colors.h` with
`python3 tools/gen_colors.py <openWRT game>/src/platform <Name> > games/<Name>/colors.h` (plus hooks for anything the game draws
straight into the screen buffer), an `icon.png` (`tools/make_icon.py`), and two lines to the `Makefile`.

Pushing a tag (`git tag v1.0 && git push --tags`) makes GitHub build every game for every system and put them on the releases page.

## TEAM a.r.g.

https://t-arg.github.io/ · Also: [openWRTgames](https://t-arg.github.io/openWRTgames/) · [C64games](https://t-arg.github.io/C64games/)

Like the games? [PayPal](https://paypal.me/TEAMargJO3RI) · [Buy Me a Coffee](https://buymeacoffee.com/TEAMarg)

License: MIT (see LICENSE). The games keep their own licenses (MIT).
