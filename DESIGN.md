# Wickwing

You are Pip, the last lit moth. The night watch sealed three colors in the cathedral so dawn could never lure another moth into a flame. Bring them back to the colony. What happens to the watch when you do is up to you.

Hold A to strike, steer with the pad. B slips through attacks. Crossing an enemy or a shot kindles the next landed strike. You can run away with that heat, set up a better angle and bring it down on a different enemy. This makes a shot as valuable as it is dangerous. Design enemies to create choices between easy damage and setting up ignition. Upgrade a single weapon with a constellation of wax seals. No bag management.

## Selection

The three [art](docs/research/art.md), [combat](docs/research/world.md) and [engine](docs/research/engine.md) briefs proposed six games. Scores below are design estimates out of five. Each pair tracks separate criteria.

| Pitch | Fun / response | Replay / builds | Visuals / discovery | Attachment / hardware | Session / long term | Feasibility / polish |
|---|---|---|---|---|---|---|
| Wickwing |5/5|4/4|5/4|4/5|5/4|5/5|
| Knell Orchard |3/3|5/4|5/5|4/3|3/5|2/3|
| Bellwound |5/5|4/5|4/4|5/4|5/4|4/4|
| Kitewake |3/3|4/5|4/5|4/2|3/4|2/3|
| Spindle Wake |4/4|4/5|5/4|4/4|4/4|4/4|
| Bellwether |3/4|4/4|4/4|5/2|4/4|3/3|

Independent reviewers split between Bellwound and Wickwing. Both pointed to the biggest weakness in Wickwing, waiting for ammunition. Give the same reward for crossing bodies as shots, and let the flame transfer to any opponent. Borrow a returning needle from Spindle Wake as an unlockable way to play. A stack of different seals makes more room for surprise than two slots. A winged gold silhouette is legible at 16 pixels and a blasted rose window can change as the player wins colors.

## Shipped design · contains spoilers

A room is the unit of commitment. You see its contents, read a windup, make a risky crossing and spend the light where it matters. The colony keeps colors between ascents. Mina saves a spark of Pip for the next try. Your seals, gold and oath belong to the current ascent.

Each of the three regions has four encounters and a guardian. The number above the arena is local to the region. The rooms combine three illustrated backdrops per region, twelve arrangements of columns and fire, and creature groups drawn from a growing pool. The two upper exits preview the next encounter. The last corridor of a region always goes to its guardian. A gate leads to another fight, including when a merchant or well awaits at its end.

| Gate | Payoff and risk |
|---|---|
| Seal | Two wax choices or restorative nectar. The first redraw in an ascent is free. Later ones cost three gold. |
| Hunt | Tougher foes, four gold and a draw starting in the rare half of the pool. Later hunts bring reinforcements. |
| Shop | Mina asks four gold for a seal. A paid redraw must leave the price of a seal. Nectar stays free. |
| Well | Restore three HP instead of taking a seal. |
| Boss | A color, two HP and a permanent change at home. |

Each creature crossing and absorbed shot can light an unlit weapon. A dash does not stockpile charges. A critical adds six damage before bonuses. The Hook sweeps, the Needle can hit on both passes, and the Talons attack every ten ticks before speed improvements. Release the pad after slipping through a foe to turn the next attack toward it. Walls block dashes. A timed dash protects against fire.

### An oath lasts until death or dawn

At the end of Jade, swear Flame for a critical blast, Ghost for longer dashes with shorter recovery and weaker ordinary hits, or Blood for ignition on injury and extra damage at half health or below. See [tradeoffs and test results](docs/balance.md). The same choice plays differently with a weapon that returns while Pip is already moving to safety.

### Wax

Each seal occupies a single bit and can be taken once per run. A gold star marks the upper half of the pool. Choosing a seal keeps all earlier effects. The pause screen lists the entire build. The book on the title records discoveries.

| Seal | Rule | Seal | Rule |
|---|---|---|---|
| Flint | One extra weapon damage | Fang | Heal on up to two wounded critical strikes per room |
| Honey | Add two maximum and current HP | Glass | Deal three more, take one more |
| Gale | Shorter dash cooldown | Rime | Critical stun, shorter against guardians |
| Ash | Criticals ignite a four-tick burn | Mica | Every fourth swing lights itself |
| Choir | Critical splashes four to the other foes | Silk | Quicker swings and needle returns |
| Pearl | Absorb the first hit per room | Thorn | Retaliate for five to every foe |
| Spur | Cut each foe crossed on a dash | Sun | Double the base critical bonus |
| Oil | Start each chamber lit | Crown | Keep the flame on a critical killing blow |

Choir carries Ash to the whole group. Rime converts outstanding burn ticks into immediate damage before Ash starts burning again. Breaking Pearl with Thorn clears every hostile projectile. Secondary damage never recursively triggers another primary hit.

### What to watch

The beetle commits to a straight charge. Sidestep and hit its tired pose. The candle holds its aim, then fires. Slip through the shot. A flea lands on the old target, so keep moving. The knight guards its front and leaves a flank. A wisp circles and banks a shot off the boundary. The assassin takes a new aim before the second cut.

Moss Bell throws a cross after charging and changes its angles at half health. Vesper leaps and fires again while recovering. The Watch fires while charging, then retargets a second slash. The later guardians brace against ordinary attacks. At half health they clear the old pattern and warn of a new four-way burst.

### The other light

After each of three specific rooms, look between the two open doors. Dash up into the broken glass. The memory travels with you even if you decline its two-HP bargain. This commits the left route. Carry all three memories to hear the Watch's confession and bring him home. Otherwise, the sky opens without him. The two outcomes have distinct skylines. A win unlocks Eclipse, and the Roost can replay the last seed with a different weapon. The seed controls rooms and offers. Your chosen gates, redrawing and secret bargains can change what follows.
