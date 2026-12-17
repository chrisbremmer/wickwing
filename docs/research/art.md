# Art and audio discovery

These are design options and budgets. Judge the implementation from the ROM.

## Wickwing

A moth lamplighter must catch the three stolen colors of the cathedral dawn. Fight through one-screen belfries. A sweeps a burning crescent hook, B dashes through an enemy shot to light the hook. The next strike casts the stolen flame back. Allow any dash to evade ordinary contact so the first room teaches movement naturally. The first archer should fire a generous, slow projectile. Give the hook a visibly brighter arc and an octave-up chime for a catch.

Pick two waxes. Their properties combine when heated. Thorn adds a delayed second hit, Amber turns kills into blast zones and Frost holds targets in place for the repeat. Offer one upgrade every two or three rooms and let the player replace one component by choosing its slot. Vaults ask you to sacrifice a light for a reroll. A revived color opens a new side route on the next ascent. Shortcuts and rescues change home windows from charcoal to colored glass.

Use stained glass, tilted rib arches, heavy outlines under carved metal, black gaps, lit sconces. Three places should change material and shape as well as hue. Jade patina and hanging chains, kiln vermilion with grinning clay spouts, and midnight glass with gilded tracery. Hero wears a saffron cloak with pale folded wings and curled feelers, brightest point against blue stone. Thorn bugs hunch before dashing. Candle eyes shut when vulnerable. Boss could wear the entire bell ceiling for a crown.

**Risk.** Ranged enemies become fuel. Constrain absorption to one shot per dash, telegraph the next shot separately, combine archers with a slower bruiser, let the easiest alternative build work without precision interception. Three similarly framed rooms will feel repetitious. Give each place a different perimeter, floor inlay and landmark.

## Knell Orchard

The orchard grows brass chimes in place of fruit. A masked thief steals a bell every night to bring spring back to one more house. Cast and recall with A. Swap places with the bell on B. Its return chord cuts vines and hits every enemy on the line. Seeds landed in bare soil grow temporary trees. Spend ripe fruit to transform the bell or keep the extra cover. Explore a looping garden with keys hidden under stumps and a greedy magpie who offers rare rootstocks for harvested bells. Each new homeowner teaches a different rootstock pairing, altering regrowth, bounce count or recall.

Use woodblock shapes, raised bark knots, cobalt shadows and pink rim light under copper leaves. The thief has a featureless cream bird mask and long red tassel. Bell uses one object and special high register. Trees and soil marks use the background. A staggered bell motif descends one note on cast and resolves on recall.

**Risk.** A swap can land in danger or rock. Expanding trees can trap a player. Require valid floor under both endpoints and stop the bell at walls. Aim assist and interesting terrain become mandatory. Inventory and gardening may compete with the combat loop. This is visually rich but less immediate than Wickwing.

## Display and animation

The ModRetro pixel art guidance distinguishes editor budgets from hardware. At 160 × 144 pixels spend most contrast on decisions. Use a light from the upper left, clustered pixels and shape-coded silhouettes. A floor should neither read as a void nor compete with shots. Test native and integer-enlarged frames. The [CGB tile map](https://github.com/gbdev/pandocs/blob/master/src/Tile_Maps.md) selects a palette, bank, priority and flip per 8 × 8 cell. [Palette memory](https://github.com/gbdev/pandocs/blob/master/src/Palettes.md) permits eight four-color background groups and eight object groups, with object index zero always transparent. Keep values apart after RGB555 quantization. Reserve two palettes for text and meters, one for flames and hazards, three for stone, shadow and floor, two for focal props. Share a dark contour across object palettes. Use brightness, motion and shape together for danger. Keep decorative animation off the same bright beat.

[OAM](https://github.com/gbdev/pandocs/blob/master/src/OAM.md) has 40 objects but only the first 10 intersecting each line survive, including horizontally hidden ones. Hide at Y zero. In 8 × 16 mode use even indices, two objects per 16 × 16 actor. One hero, three standard foes, two bullets aligned spend all ten slots. Lower the enemy count or use single-column minions for extra bullet pressure. Reserve OAM order for player, damaging shots, enemies, weapons, then decorations. Never create a damaging shot you cannot show. Use background tiles for floor effects and oversized boss ornament. Test over consecutive crowded frames. Keep an independent art budget for the title since it need not coexist with gameplay in VRAM.

Plan walk poses with alternating feet and one-pixel bob. Give telegraphs their own compressed or expanded pose. Show enemy direction through eyes, cast arm or lean. Retain a short recovery stance. At 60 refreshes per second try 6-frame footfalls, 2-frame impact freeze and 12–24-frame wind-ups, then measure at the actual simulation cadence. Verify motion against collision boxes.

## Sound

The [APU overview](https://github.com/gbdev/pandocs/blob/master/src/Audio.md) describes two pulses, wave and noise. Double CPU speed does not double APU speed. [hUGEDriver](https://github.com/SuperDisk/hUGEDriver) shows a GBDK VBlank callback and explains how to recover a stolen wave channel. A tiny register sequencer is another option for hand-composed short patterns. Protect pulse 2 melody and wave bass. Let sweep pulse 1 hold a response phrase between dash, catch and pickup sounds. Noise plays brushed percussion, then dry crunch on impact. Reserve a stronger falling interval for damage, a single thin rising pitch for wind-up and a high broken chord for loot. Arbitrate by priority and duration so constant attacks cannot mask warnings. Give each place a new rhythm with the opening motif returning in a different register. A cadence should resolve on rescue, turn downward on defeat. Test separate music and effects toggles after a power cycle and silence when both are off.
