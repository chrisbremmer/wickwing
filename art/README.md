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
