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
