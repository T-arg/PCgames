# TEAM a.r.g. PC games: make            builds every game into build/
#                       make BlobAttack  builds one game
# On a Mac it also makes "build/<Title>.app": double-click it, no Terminal window.
# Needs a C++ compiler and SDL2 (see README.md). Windows: MSYS2 MinGW64.
# -Wno-c++11-narrowing: the Arduboy has 16-bit ints, so the games put an int into an int16_t (clang on the Mac stops there)
SDL_CFLAGS ?= $(shell sdl2-config --cflags)
SDL_LIBS   ?= $(shell sdl2-config --libs)
CXX        ?= c++
CXXFLAGS   ?= -O2
EXE        := $(if $(filter Windows_NT,$(OS)),.exe,)
MAC        := $(filter Darwin,$(shell uname -s 2>/dev/null))

# game folder name and window title. Each game: games/<Name>/src (the Arduboy sketch, unchanged),
# games/<Name>/pc.cpp (includes the sketch, then colors.h: colour mode and PC extras), games/<Name>/icon.png
GAMES := BlobAttack ChickenCross TrollyFish Sirene YumYum Begemmed VirusLQP79 EscaperDroid MysticBalloon
BlobAttack_TITLE   := Blob Attack
ChickenCross_TITLE := Chicken Cross
TrollyFish_TITLE   := Trolly Fish
Sirene_TITLE       := Sirene
YumYum_TITLE       := YUM YUM
Begemmed_TITLE     := BEGEMMED
VirusLQP79_TITLE   := VIRUS LQP-79
EscaperDroid_TITLE := Escaper Droid
MysticBalloon_TITLE := Mystic Balloon

PLATFORM := platform/pf_sdl.cpp $(wildcard platform/*.h) $(wildcard sound/*/*.h)

all: $(GAMES)

$(GAMES): %: build/%$(EXE) $(if $(MAC),app-%)

build/%$(EXE): games/%/pc.cpp games/%/colors.h games/%/src/* $(PLATFORM)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -std=gnu++17 -w -Wno-c++11-narrowing -DPCG_NAME='"$*"' -DPCG_TITLE='"$($*_TITLE)"' \
	  -Iplatform -Isound/atm -Igames/$*/src $(SDL_CFLAGS) \
	  games/$*/pc.cpp platform/pf_sdl.cpp $(SDL_LIBS) -o $@

# macOS app: build/<Title>.app with the game and its icon
app-%: build/%
	@A="build/$($*_TITLE).app"; rm -rf "$$A"; mkdir -p "$$A/Contents/MacOS" "$$A/Contents/Resources"; \
	cp build/$* "$$A/Contents/MacOS/$*"; \
	printf '<?xml version="1.0" encoding="UTF-8"?>\n<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">\n<plist version="1.0"><dict>\n<key>CFBundleExecutable</key><string>$*</string>\n<key>CFBundleIdentifier</key><string>io.github.t-arg.$*</string>\n<key>CFBundleName</key><string>$($*_TITLE)</string>\n<key>CFBundleDisplayName</key><string>$($*_TITLE)</string>\n<key>CFBundleIconFile</key><string>icon</string>\n<key>CFBundlePackageType</key><string>APPL</string>\n<key>CFBundleShortVersionString</key><string>1.0</string>\n<key>LSMinimumSystemVersion</key><string>11.0</string>\n<key>NSHighResolutionCapable</key><true/>\n</dict></plist>\n' > "$$A/Contents/Info.plist"; \
	if [ -f games/$*/icon.png ]; then I=build/$*.iconset; rm -rf $$I; mkdir -p $$I; \
	  for s in 16 32 128 256 512; do sips -z $$s $$s games/$*/icon.png --out $$I/icon_$${s}x$${s}.png >/dev/null; \
	    sips -z $$((s*2)) $$((s*2)) games/$*/icon.png --out $$I/icon_$${s}x$${s}@2x.png >/dev/null; done; \
	  iconutil -c icns $$I -o "$$A/Contents/Resources/icon.icns"; rm -rf $$I; fi; \
	echo "made $$A"

clean:
	rm -rf build

.PHONY: all clean $(GAMES)
