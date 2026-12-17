# Cartridge design

Read [hardware investigation](docs/research/engine.md) for documented limits, alternate engines and primary sources. Target CGB-only, GBDK C, double speed, MBC5 + battery RAM. Build an independent native cartridge and a GB Studio plugin adapter for the official preview. Use banked calls at module boundaries, keep the signed background addressing mode, separate the two video banks and reserve objects for action. Record timing from the emulated LCD, alongside controller input and black-box runs.

## Probe

`make probe` measures a synthetic comparison case, 12 records updated, near-test against the first, two OAM moves each. PyBoy advanced 600 simulation ticks in 600 displayed frames at KEY1 0x80. Last observed line 3, peak visible line 5 on the original build. This measures a lower bound on real work. It does not test sprite overflow, full gameplay, or a physical unit.

## Release layout

GBDK 4.5.0 targets the SM83 in CGB double speed. The native cartridge is 16 × 16 KiB with 8 KiB external SRAM. The unused banks allow expansion. The compiled program uses one ordinary WRAM window and no WRAM swaps. The fixed WRAM figure below is allocated data reported by romusage, excluding the call stack. Leave the default stack bank selected. No interrupts perform game logic.

| Bank | Contents | Linked bytes |
|---|---|---|
| 0 | Main, fixed video loaders, registers and library code | 2,153 |
| 1 | Navigation, rewards, death and progression | 2,207 |
| 2 | Combat, aiming, collision, six species and guardians | 7,852 |
| 4 | Journal and four-channel sequencer | 5,208 |
| 5 | Menu typography, dialogue and composition | 6,052 |
| 6 | Object sheets, colors and pointer table | 4,168 |
| 7–10 | Region and title pictures | 8,864 each |
| 11 | Object allocator and HUD | 2,966 |
| 12 | Engraved seals, glyphs and meters | 1,536 |
| 13 | Routes, reinforcements and drops | 1,559 |
| Fixed WRAM | Data including frame buffers for tile IDs and attributes | 1,141 |

Use the SDK's romusage with dist/wickwing.noi. Banked functions expose module entry points. The fixed loader reads the picture pointer before selecting the owning bank and restores the previous bank on return. Keep code in the owning bank while using constant tables.

### Timing and video

A single call to vsync precedes the input sample and step. Combat has no catch-up loop. Freeze counters accept buffered buttons. Transitions stage an inactive 32 × 32 map while the old scene is visible and swap only after vertical blank. After boot the LCD stays enabled. The 20 × 18 view uses the top two rows for status. Whole-room transitions and menus have independent loading time. An early revision with the LCD off during loads produced white frames. Writing SCX after the wait also fixed a row split found during impact shake.

VRAM bank zero uses object tiles 0–113, then the signed background region with up to 160 scenery tiles and 96 UI tiles. Bank one keeps guardian sprites and the extra title patterns. Room art fits completely in bank zero. Portraits, including the alternate ending, only use bank one and the shared blank. The generator verifies these invariants. Six scenery palettes, two UI palettes and eight object palettes fit RGB555 memory.

One actor consumes two 8 × 16 objects. Bosses have two nonoverlapping rows of four objects. The player, hostile shots and enemies reserve their slots before the weapon effect. When a proposed 16-pixel column might exceed ten on a line, a short interval sum checks every line that column would touch. Suppress visual effects under pressure. The collision pool for the Needle is independent. Cinders are admitted only when the conservative object budget allows them. See [observed limits](docs/verification.md).

### World update

The run seed is an odd 16-bit value mixed from title timing and DIV. The host validation also includes even nonzero seeds. The layout stream mixes depth and route with the seed, then uses a three-shift xorshift. A second saved state advances for offers. Fight simulation draws no loot rolls. The arrays hold three foes, four hostile shots, one Needle and three wall or fire sockets. Movement checks both axes. Locked attacks advance with an integer line error accumulator. New waves spawn at the far edge and preserve the hero's cooldown, position, shield, drains and light.

### Battery records

Slots start at A000 and A100 in SRAM bank zero. All numbers wider than a byte are little endian. On boot, validate both independent records, compare generations using modular distance, and restore the newer valid record. Reuse the other slot. Write an invalid marker first, then payload and checksum, finally A5. A bad pair boots a default profile with both audio switches on. A power loss can drop the newest checkpoint.

| Offset | Data |
|---|---|
| 0–5 | Commit byte, WK signature, version 1 and 16-bit generation |
| 6–17 | Seen mask, best score, music, effects, wins, colors, secrets, endings, deaths and unlocked weapon index |
| 18–25 | Seed, equipped mask, offer stream and score |
| 26–37 | Active, depth, HP, max HP, arm, gold, difficulty, route, memories, reserved, redraws and oath. The last field is named visited in the v1 struct. |
| 38–39 | CRC-16/CCITT-FALSE covering offsets 1–37 |

Enter a room to commit its starting state. Combat uses a separate structure. A settings save inside a cleared room cannot collect its rewards again because the entry record changes only after taking an exit. Death and victory write an inactive record. Upgrading a format needs explicit migration and cold-boot tests.

### Music

The sequencer in src/sound.c drives pulse melody, a wavetable bass, answering pulse and percussion. Prioritized effects can temporarily displace accompaniment and noise. Late boss phases jump to an accelerated refrain. Persistent flags control effects separately from music. No pre-rendered samples, external engine binaries or ROM dependencies are distributed.
