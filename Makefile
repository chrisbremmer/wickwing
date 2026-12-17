GBDK_HOME ?= $(HOME)/Library/Application Support/modretro-chromatic/toolchain/.local/gbdk
PYTHON ?= $(HOME)/Library/Application Support/modretro-chromatic/toolchain/.local/pyboy-venv/bin/python
CCGB = "$(GBDK_HOME)/bin/lcc"
ROM = dist/wickwing.gbc
all: $(ROM)
probe:
	mkdir -p build
	$(CCGB) -Wm-yC -Wl-yt0x1B -Wm-ya1 -Wl-j -o build/probe.gbc tools/probe.c
	"$(PYTHON)" tools/probe.py
.PHONY: all probe
ASSETS = build/pic0.c build/pic1.c build/pic2.c build/pic3.c build/picobj.c
build/pictures.h: $(wildcard art/*.py)
	mkdir -p build
	"$(PYTHON)" art/make.py
build/type.c: tools/letters.py
	mkdir -p build
	"$(PYTHON)" tools/letters.py
$(ROM): build/pictures.h build/type.c $(wildcard src/*.[ch])
	mkdir -p dist
	$(CCGB) -Wm-yC -Wm-yo16 -Wl-yt0x1B -Wm-ya1 -Wm-ynWICKWING -Wl-m -Wl-j -Isrc -Ibuild -o $(ROM) src/*.c $(ASSETS) build/type.c
adapter: $(ROM)
	"$(PYTHON)" tools/adapter.py
.PHONY: adapter
contracts: tools/combat.c src/fight.c src/route.c
	mkdir -p build
	$(CC) -std=c99 -O2 -Wall -Wextra -Werror -Isrc $^ -o build/combat
	build/combat
smoke: $(ROM)
	"$(PYTHON)" tools/pilot.py --smoke --stress --capture build/screens
.PHONY: contracts smoke
verify: $(ROM) contracts
	"$(PYTHON)" tools/pilot.py --stress --capture build/screens
	"$(PYTHON)" art/check.py
footage: verify
	"$(PYTHON)" tools/footage.py
.PHONY: verify footage
