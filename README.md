# Wickwing

**A moth, a stolen sunrise and a hook that catches fire.** A short action RPG for Game Boy Color and ModRetro Chromatic.

[Download the 256 KiB cartridge](https://github.com/chrisbremmer/wickwing/releases/download/v1.0.0/wickwing.gbc) · [Watch 30 seconds of gameplay](https://github.com/chrisbremmer/wickwing/releases/download/v1.0.0/wickwing.mp4) · [Release checks](docs/verification.md)

![Frames captured in PyBoy from the release cartridge](docs/screens.png)

The Watch locked daylight in a cathedral. He says he did it for your own good. Climb fifteen chambers as Pip, the last lamplighter. Win back three colors for the Roost and find out what frightened the Watch.

## The first thirty seconds

Press A twice. Hold A as you approach the beetle. When it winds up, dash through it with B. Release the pad while holding A to turn back on the foe you crossed. A star means your next hit is a critical. You can save that hit for somebody else.

After a fight, move up through a marked gate. The label tells you what lies ahead. Take a seal from this room before entering the next. The red hearts each hold two HP. Gold bars show dash recovery.

| Chromatic | Plugin keyboard | Action |
|---|---|---|
| D-pad | Arrows | Move and aim in eight directions. Choose rewards or browse seals. |
| A | Z | Attack, confirm, open the guide from pause |
| B | X | Dash, back out or redraw an offer |
| Start | Enter | Pause, inspect the build or resume |
| Select | P | Audio settings from title or pause. Replay the previous seed at the Roost. |

The title offers **Continue** when a run is active. It restores the start of the current room. A reward becomes permanent for that run when you enter the next room. Use Start, then A, then Select to reach the abandon prompt. B cancels it.

## Three ways back up

- The Wick Hook sweeps a broad arc. After the first guardian, the Needle becomes available for future runs. Line up its return by moving between throws.
- Overcome Vesper to unlock the Talons. Stay close enough to make rapid strikes count.
- A victory opens Eclipse. At the Roost, left and right change weapons and up or down changes difficulty.

Pick an oath after the first guardian. Sixteen seals can change what happens on a dash, hit, critical or injury. Try Ash with Choir. Defeated enemies are not the only thing that can hold a spark.

## Rebuild the cartridge

The native game uses GBDK-2020 4.5.0, GNU Make and Python 3. Defaults use the ModRetro plugin toolchain on macOS. A fresh checkout builds the graphics and linker symbols locally.

```sh
make
make verify
```

For a separate SDK, point Make at the directory containing bin/lcc. Install the [test dependencies](requirements.txt) only for emulator checks. A C99 compiler runs the host simulation.

```sh
python3 -m venv build/env
build/env/bin/python -m pip install -r requirements.txt
make GBDK_HOME=/path/to/gbdk PYTHON=build/env/bin/python verify
```

The release cartridge is [dist/wickwing.gbc](dist/wickwing.gbc). For the optional browser adapter, create an unused GB Studio 4.3.2 color-only blank Adventure project using the Chromatic plugin at `build/studio` and select it. Run `make adapter`, then use the plugin's web preview. The adapter generates a project-local engine plugin from this source. Set STUDIO_APP to the appData directory for another GB Studio installation. Do not use an existing authored project as that scratch project.

[Design and spoiler guide](DESIGN.md) · [Hardware and save format](ARCHITECTURE.md) · [Art](art/README.md) · [Balance](docs/balance.md) · [Milestones](ROADMAP.md) · [Status](STATUS.md) · [Changes](CHANGELOG.md)
