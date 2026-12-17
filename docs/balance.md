# Wickwing balance report

**The dash bot cleared 47.9% of normal campaigns and 8.9% on Eclipse.** Across all 19,968 simulated attempts, no arena reached the 2,700-tick timeout. These rates describe a deterministic bot. Human difficulty, enjoyment, input latency and physical cartridge behavior need separate playtests.

## Reproduce the results

From the repository root with Make and a C99 compiler, run the standard contracts and then the two optional comparisons.

```sh
make contracts
build/combat --seals --oaths
```

The second command repeats the standard suite. Its 19,968 attempts include 3,072 standard campaigns, 12,288 bonus-seal campaigns and 4,608 fixed-oath campaigns. The same seeds recur across conditions so the comparisons are paired.

The standard tests also passed with address and undefined behavior sanitizers on a host with Clang.

```sh
mkdir -p build
clang -std=c99 -O1 -Wall -Wextra -Werror -fsanitize=address,undefined \
  -Isrc tools/combat.c src/fight.c src/route.c -o build/combat_san
build/combat_san
```

## What the bot does

[The harness](../tools/combat.c) calls the cartridge's [combat](../src/fight.c) and [room and reward](../src/route.c) functions directly. It pursues the nearest enemy, avoids obstacles using a four-pixel navigation grid and holds A. Every eight simulation ticks it reconsiders movement. The dash policy also taps B near an enemy or a nearby windup. It cannot inspect enemy timers or respond to incoming shots directly.

Each condition uses 256 odd seeds spread across the 16-bit range. The bot chooses between the two ordinary exits at random, picks a random seal or the first shop offer, takes healing below four HP or when unable to pay, and collects the two-HP guardian and three-HP spring heals. It skips rerolls and hidden vaults. After the first guardian, the standard policy assigns an oath by sample index modulo three. This models ordinary routes with a simplified economy. Navigation between cleared rooms, menu time, secrets, saving and presentation are outside these runs.

## Review criteria

These are tuning targets for this bot, separate from assertions that stop a failing build.

| Check | Review threshold | Observed |
| --- | --- | --- |
| Reachability and completion | No blocked door paths or combat timeouts | Passed |
| Basic mastery | Walk-only policy clears fewer than 5% on normal | 2 of 768, or 0.3% |
| Normal challenge | 30–60% dash wins across weapons | 368 of 768, or 47.9% |
| Eclipse challenge | 3–15% dash wins, every weapon can win | 68 of 768, or 8.9% |
| Weapon choice | Within 10 percentage points on normal | 2.7 points |
| Oath choice | Within 10 percentage points on normal, pooled across weapons | 5.5 points |
| Pacing | 60–90 seconds of combat per normal dash win, averaged by weapon | 66–67 seconds |

The contract suite exercises 2,067,369 reachable room states across all 65,535 nonzero seeds. It checks sockets and doors, flood-fills distinct wall records, tests both reinforcement entry heights across the seed set, and checks that a second wave preserves spent shield, flame and healing charges. It tests all 65,536 owned-seal masks with representative loot rolls. Further assertions cover motion, damage, buffered inputs, replay determinism, projectile limits, enemy warnings, shield flanking, boss transitions, linked seals and all three oaths.

## Weapon results

Each win count is out of 256 attempts. Times are mean simulated combat seconds in successful dash runs at 59.73 ticks per second. They exclude room transitions and time spent reading choices.

| Weapon | Normal walk | Normal dash | Normal seconds | Eclipse walk | Eclipse dash | Eclipse seconds |
| --- | --- | --- | --- | --- | --- | --- |
| Hook | 1 | 118 | 66.30 | 0 | 27 | 80.04 |
| Needle | 0 | 125 | 66.56 | 0 | 14 | 81.47 |
| Talons | 1 | 125 | 67.31 | 0 | 27 | 77.62 |

The needle is the weakest Eclipse result. This bot approaches enemies even with a ranged weapon. Check aimed throws and return paths in the emulator before changing its damage.

## Oath comparisons

The fixed-oath test applies the same oath after the first guardian on every surviving run. Each cell again contains wins out of 256 attempts, including losses before the choice.

| Oath | Normal hook | Normal needle | Normal talons | Eclipse hook | Eclipse needle | Eclipse talons |
| --- | --- | --- | --- | --- | --- | --- |
| Flame | 104 | 117 | 126 | 21 | 15 | 31 |
| Ghost | 137 | 142 | 110 | 38 | 22 | 29 |
| Blood | 112 | 116 | 136 | 16 | 16 | 33 |

- **Flame** adds two damage to a lit strike and hits every other foe for two. Choir raises the secondary hit to six. Choir and Ash together carry the burn to those targets.
- **Ghost** stretches the dash from seven to nine ticks and cuts cooldown from 36 to 27 ticks, or 22 to 17 with Gale. Unlit weapon hits lose one damage. Two ticks of invulnerability remain after travel. The longer dash rewards spacing, especially when planning a needle return.
- **Blood** lights the weapon on actual HP loss. At half health or less, weapon hits gain three damage. Pearl's shield prevents that ignition. Fang can heal the hero above the bonus threshold.

Ghost leads with hook and needle. Blood leads with talons. To keep Ghost with Gale from covering nearly its entire cooldown, Ghost has 11 protected ticks in total. The late guardians brace through unlit hits during attack poses, then clear old projectiles before warning of a four-shot burst at half health. The Watch follows the burst with a double charge whose second cut takes a fresh aim.

## Seal sensitivity

The bonus-seal test grants one extra seal at the start and uses the normal dash policy. This changes future offers and survival opportunities. Treat the result as a measure of the advantage of a head start. The strongest results were Pearl and Fang. Glass cost the reckless bot more wins than its extra damage bought.

| Bonus seal | Hook | Needle | Talons |
| --- | --- | --- | --- |
| None | 118 | 125 | 125 |
| Flint | 159 | 162 | 168 |
| Honey | 160 | 174 | 172 |
| Gale | 166 | 178 | 180 |
| Ash | 160 | 176 | 158 |
| Choir | 177 | 189 | 176 |
| Pearl | 230 | 233 | 235 |
| Spur | 167 | 175 | 169 |
| Oil | 161 | 171 | 163 |
| Fang | 216 | 222 | 226 |
| Glass | 66 | 101 | 111 |
| Rime | 202 | 196 | 215 |
| Mica | 145 | 155 | 166 |
| Silk | 160 | 178 | 142 |
| Thorn | 155 | 172 | 165 |
| Sun | 185 | 197 | 201 |
| Crown | 135 | 148 | 132 |
