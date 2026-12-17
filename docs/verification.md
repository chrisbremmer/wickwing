# Wickwing 1.0.0 · release evidence

The native cartridge passed the emulator release gate. **No physical Chromatic or cartridge was tested or written.** The results below describe the specified ROM and emulator. Speaker balance, physical button feel and power-cycle behavior on a particular cartridge remain unverified.

| Artifact | SHA-256 |
|---|---|
| Native release | `90dae7f272cc011455a00df7d2c6c5f31243c458e62e4e2a2b06014f633f91e5` |
| GB Studio preview cartridge | `865a280b5501710c607e2c88b31494fc826fe1c90d72310b784734455b1b8f8b` |

A clean archive of 5a6b083 rebuilt the native cartridge byte for byte with the plugin's GBDK 4.5.0 compiler on macOS arm64. The header reads WICKWING, CGB-only, MBC5 + RAM + battery, 262,144 ROM bytes and 8,192 SRAM bytes. Chromatic ROM inspection verified the header and boot logo. The independent pilot checked both cartridge checksums.

The plugin's web export compiles separately using GB Studio 4.3.2 and the local engine adapter. Its CLI emitted a Node DEP0190 deprecation warning. The launch menu was observed in the built-in browser. Running each cartridge through the same PyBoy inputs produced identical frames at eight checkpoints across startup, movement, pause, dash and attack, plus matching initial save fields with valid CRCs. This covers a sample of the web build. Use the native release ROM for cartridge use.

## Reproduce

```sh
make probe
make verify
build/combat --seals --oaths
python3 tools/pilot.py --smoke --pairs 6
python3 tools/pilot.py --smoke --compare build/studio/build/web/rom/wickwing.gbc
```

Use the Python environment from the [build guide](../README.md). The last line requires a web export. The [technical investigation](research/engine.md) separates theoretical limits from measurements. The standalone probe delivered 600 steps over 600 frames. The game checks are separate.

## What ran

PyBoy 2.7.0 started each test from the compiled cartridge. The controller reads telemetry via its matching linker symbols. It presses ordinary buttons and does not patch running game memory. The stress set and save tests supply artificial battery inputs. The campaign tests start with a blank battery, then carry it between runs to prove unlocks.

| Seed | Arm and oath | Mode | Memories | Active frames | Misses | Peak visible LY |
|---|---|---|---|---:|---:|---:|
| 61799 | Hook and Flame | Daybreak | 3 | 3,090 | 0 | 66 |
| 1039 | Needle and Ghost | Daybreak | 0 | 3,551 | 0 | 74 |
| 10307 | Talons and Blood | Eclipse | 3 | 3,724 | 0 | 68 |
| 21 fixture starts | All seals, three weapons | Eclipse | — | 6,016 | 0 | 87 |

All three runs won, crossed each guardian's phase boundary, triggered four audio channels, and together reached both epilogues. Follow-up cold boots checked progression, oath retention and seed replay. The stress suite reached four hostile shots and three-foe encounters. Across the reported 16,381 measured combat frames the peak object count was 17 with at most 10 on one line. The monitor compares the update counter between active frames. It excludes menus, transitions, cleared rooms and the first few frames after a room loads. Peak LY samples the visible LCD scanline at the end of a step. These are emulator observations, not a guarantee of worst-case CPU time.

The [pilot](../tools/pilot.py) also checked music activity and silence, title controls, pause isolation, guide pages, abandon and cancel, a cold settings reload, a paid redraw, purchase and equipment state, incoming damage, defeat, retry, invalid versions and fields, sequence wrap, interrupted writes, single-slot damage and total save loss. Pairing six seeds with two loot policies produced 12 wins for a frame-precise dash controller and none for its chase-only counterpart. The slower host policy gives different results in the [balance report](balance.md).

## Visual checks and known limits

The [art harness](../art/check.py) sampled the title blink, moving torches and open gates with both background maps visible in turn. The review found a shake-related HUD tear and verified the timing fix over two first-room traces. Consecutive frame review found no blank post-title frames during a secret clear. Both 160 × 144 images and integer enlargements were inspected.

Under the deliberately overloaded fixture set, 7 of 1,545 active Needle frames could not fit another object on their scanline. The game prioritizes Pip, incoming shots and enemies. The Needle continues to move and hit during that brief visual omission. No Hook or Talon swing was omitted across 631 and 710 active frames respectively. The art test uses an in-memory emulator breakpoint to align the previous step with its shadow sprites. It runs separately from timing trials.

The [gallery](screens.png) and gameplay video use the compiled ROM. Run `make footage` with FFmpeg installed. The video cuts between controller-driven encounters at 60 frames per second and uses the emulator audio with level adjustment.
