# TEAM a.r.g. PC games: make            builds every game into build/
#                       make BlobAttack  builds one game
# Needs a C++ compiler and SDL2 (see README.md). Windows: MSYS2 MinGW64.
SDL_CFLAGS ?= $(shell sdl2-config --cflags)
SDL_LIBS   ?= $(shell sdl2-config --libs)
CXX        ?= c++
CXXFLAGS   ?= -O2
EXE        := $(if $(filter Windows_NT,$(OS)),.exe,)

# game folder name and window title. Each game: games/<Name>/src (the Arduboy sketch, unchanged),
# games/<Name>/pc.cpp (includes the sketch, then colors.h for the colour mode)
GAMES := BlobAttack
BlobAttack_TITLE := Blob Attack

PLATFORM := platform/pf_sdl.cpp $(wildcard platform/*.h) $(wildcard sound/*/*.h)

all: $(GAMES)

$(GAMES): %: build/%$(EXE)

build/%$(EXE): games/%/pc.cpp games/%/colors.h games/%/src/* $(PLATFORM)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -std=gnu++17 -w -DPCG_NAME='"$*"' -DPCG_TITLE='"$($*_TITLE)"' \
	  -Iplatform -Isound/atm -Igames/$*/src $(SDL_CFLAGS) \
	  games/$*/pc.cpp platform/pf_sdl.cpp $(SDL_LIBS) -o $@

clean:
	rm -rf build

.PHONY: all clean $(GAMES)
