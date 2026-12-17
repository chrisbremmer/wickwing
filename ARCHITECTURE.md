# Cartridge design

Read [hardware investigation](docs/research/engine.md) for documented limits, alternate engines and primary sources. Target CGB-only, GBDK C, double speed, MBC5 + battery RAM. Build an independent native cartridge and a GB Studio plugin adapter for the official preview. Use banked calls at module boundaries, keep the signed background addressing mode, separate the two video banks and reserve objects for action. Record timing from the emulated LCD, alongside controller input and black-box runs.

## Probe

`make probe` measures a synthetic comparison case, 12 records updated, near-test against the first, two OAM moves each. PyBoy advanced 600 simulation ticks in 600 displayed frames at KEY1 0x80. Last observed line 3, peak visible line 5 on the original build. This measures a lower bound on real work. It does not test sprite overflow, full gameplay, or a physical unit.
