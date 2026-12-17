# Wickwing contributor guide

Build with Make from the repository root. Keep cartridge content original, test actual ROM frames and keep generated player dependencies and batteries out of git. No device writes without explicit permission. Match the controls in DESIGN.md. Profile with the compiled cartridge and keep host tests deterministic.

Combat owns fight.c and fight.h. Art owns art/. Audio and persistence own sound and save. Integration owns navigation, rendering, balance, packaging and docs. Coordinate struct changes before editing. Keep STATUS.md current. Verify save migrations before changing serialized bytes.
