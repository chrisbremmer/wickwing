# Cartridge illustration guide

The characters, architecture, mosaics and lettering are editable pixel grids. A dot is transparent on objects and the darkest tone on stone. The next three tones use `x`, `o` and `w`. All colors are reduced to RGB555 before cartridge encoding.

Run `python3 art/make.py` at the project root. It checks palette separation, cell bounds, frame dimensions and tile budgets while emitting GBDK data into `build/`. The native-size PNG projections and integer-scale studies from `python3 art/preview.py` require Pillow. Use them to compare silhouettes, anchor feet and inspect pixel joins. Capture the compiled ROM through the pilot as well. The preview has neither a real HUD nor hardware priority.

## Art direction

Follow the brightest yellow. It belongs to the lamplighter. Scarlet and ivory shot cores need an ink outline on every floor. Wind-ups open the eyes, flash a weapon or compress the whole silhouette. Tired poses lower a guard or close the eye. Keep anchor positions steady between related poses.

Jade uses cool flagstones under hanging greenery, the Kiln has an iron frame of chained pipes and vents, and Glass is built around pointed lancets and cut gems. Each floor has one emblem specific to its guardian, a moth nave and a bell nave. Paint flat ornaments at floor value. Keep the high contrast for solid blocks, fire and exits. The top corners and bottom edge carry material detail so the central fighting space can stay quiet.

## Layout

The cartridge uses signed background indexing. Tiles 0 through 159 in VRAM bank zero are scenery. The next 96 belong to the font and interface. The second VRAM bank carries up to 256 more scenery tiles. Attribute bit 3 selects this extension. The first 17 arena patterns have fixed numbers. Tile zero is dark, then each group of four holds a block, a hazard, a door or a crack. These 2 × 2 patches are in reading order. Room tile maps are 20 × 18.

The actor dictionary lives in ROM bank 6. Tiles are stored in 8 × 16 columns. Index the top row of a wide actor from left to right, then start the next row. The hero takes tile pairs starting at 0, 4, 8 and 12. Normal and wind-up frames begin at 16 with eight tiles per species. Hook arcs begin at 64 and 68. Shots, sparks and a star begin at 72. Tired poses begin at 80 with four tiles per species. Talons begin at 104 and 108, then a vertical needle starts at 112. In VRAM bank one, each guardian uses two sets of sixteen tiles. Keep all object indices below 128 in each bank.

Banks 7 through 10 each contain one Picture, in order Jade, Kiln, Glass and the title. Read a picture pointer in bank 6 before switching. Keep the structure fields and the encoder in sync. Do not assign scenery palettes 6 or 7. The HUD and font own them.

## Interludes

Map 1 of the title illustration carries the three panoramic strips in columns 2 through 17. The Roost occupies rows 0 through 2, the snuffed lantern rows 3 through 5, and first light rows 6 through 8. Render the unlocked Roost towers with palettes 2, 1 and 5 for Jade, Kiln and Glass. Mask a locked tower attribute with 8 to leave its tile bank intact while changing its palette to 0. The three weapon emblems occupy columns 0 through 5 of rows 9 and 10. Preserve both the map and attribute planes when moving any of these strips to the menu.

In the same interlude map, rows 11 through 13 hold five portraits. Each is four columns wide. Mina, Vesper, the Watch, the reflected butterfly and the glass key appear in that order. A small gold moth for the guide and sound menu occupies columns 0 through 2 of rows 14 and 15.

Map 2 shares these coordinates. It replaces the sunrise in rows 6 through 8 with the lantern left for the Watch. The full bank of title and interlude art uses 400 of 416 scenery patterns. Each arena uses 159. Keep arenas below 161 patterns so they fit in VRAM bank zero. The only pattern from that bank referenced by the interlude maps is blank tile zero. The other patterns are loaded in VRAM bank one with the title and can remain resident throughout the entire run.

## Ambient animation

The first title map reserves four replacement tiles for the blink. Write the four entries of `EYES_SHUT` or `EYES_OPEN` at column 9, row 3 as a 2 × 2 patch. Every nave reserves six patterns for three torch poses. Cycle `FLAME_A`, `FLAME_B`, `FLAME_C`, `FLAME_B` at columns 1, 7, 12 and 18, row 2, as 1 × 2 patches. The generator checks the bank bit and palette of every affected cell. The bitmap swaps leave the attributes untouched.

## ROM checks

After the build, run `python3 art/check.py` in the PyBoy environment. It checks the title blink, torch poses and open gates against both hardware tile maps and writes evidence to `build/motion/`. The weapon checks use the synthetic high-load batteries from the pilot. A transient PyBoy breakpoint at the start of the next sound tick lets the test read the previous simulation alongside its completed shadow OAM. Sampling at an arbitrary frame boundary can mix two ticks. The check reports when a weapon animation had no corresponding object and fails if there was room even by a conservative line budget. A crowded line can legitimately suppress an effect. Timing and end-to-end tests belong in the uninstrumented pilot.
