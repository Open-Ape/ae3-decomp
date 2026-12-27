# The costumes

The player can wear seven costumes ("morphs"). Each gives other attacks for a limited time. This page says what they can do,
where their numbers come from, and how the code is built. Class names in the sources are ours; the names of attacks in
quotation marks are the original ones. Addresses are those of the American version, frames are 1/60 second.

| Number | Name in files | Costume | What is special | Source |
|---|---|---|---|---|
| 0 | `nrm` | the normal clothes | the gadgets; energy grows by itself | [costume_change.cpp](../../src/game/player/costume_change.cpp) |
| 1 | `knt` | Fantasy Knight | a shield that blocks by itself | [knight.h](../../include/game/player/knight.h), [knight.cpp](../../src/game/player/knight.cpp) |
| 2 | `cow` | Wild West Kid | shoots from a distance | [cowboy.h](../../include/game/player/cowboy.h), [cowboy.cpp](../../src/game/player/cowboy/cowboy.cpp) |
| 3 | `nin` | Miracle Ninja | runs along walls and on ropes, glides, has two helpers | [ninja.h](../../include/game/player/ninja.h), [ninja.cpp](../../src/game/player/ninja.cpp) |
| 4 | `mgc` | Genie Dancer | the genie, and dances | [magician.h](../../include/game/player/magician.h), [magician.cpp](../../src/game/player/magician.cpp) |
| 5 | `kfu` | Dragon Kung-Fu Fighter | strikes and kicks in a row | [kungfu.h](../../include/game/player/kungfu.h), [kungfu.cpp](../../src/game/player/kungfu.cpp) |
| 6 | `hro` | Cyber Ace | laser, dashes on the ground and in the air | [hero.h](../../include/game/player/hero.h), [hero.cpp](../../src/game/player/hero.cpp) |
| 7 | `ape` | Super Monkey | knocks, greets, dances | [travel_actions.h](../../include/game/player/travel_actions.h), [travel_actions.cpp](../../src/game/player/travel_actions.cpp) |

The number is `PlayerCostumeKind` in [settings.h](../../include/game/player/settings.h). A model is named after the character and
the costume: `pl_b_knt` is the boy as the knight, `pl_g_knt` the girl.

## What it costs and how long it lasts

- **Energy.** `PlayerStatus::costumeEnergy` (`0x00649924`). **One change costs 100.** A big item gives 100, a small one 10. In
  the normal clothes energy also grows by itself: 5 per second, 10 while the player hides (`Costume::refillEnergy`).
- **Time.** A costume lasts `costume_time` seconds, a column of `costumeconfig.exdb`. While one is worn, a big item gives the
  full time and a small one a tenth. If that is more than fits, the clock stands still for 3 seconds (`Costume::addTime`).
- **The end.** The costume goes away when the time is over or when the player asks for it (`Costume::mayChangeBack`). Falling
  out of the stage in a costume costs only the costume (`CostumeAction::checkFall`).
- The clock runs only in stages that allow costumes and do not have the flag 0x100 of `PlayerBody::stageFlags`, and not while
  the costume is being put on. An action with `STATE_KEEPS_COSTUME` holds it just above 0, so that it is not cut off.

## Putting it on and taking it off

`Dress` (table `0x006B1CD8`, [dress.cpp](../../src/game/player/dress.cpp)) is a chain of steps:

1. `begin`: the player jumps up. `gather`: the stage is told, and the menu opens. `leap`: with less than 100 energy the player
   falls down again from here.
2. `hang`, `choose`: the menu. A quick change takes the saved costume instead; the Japanese version does not have it.
3. `change`: colors and light, while the files of the costume are loaded.
4. `finish`: waits for the files, **takes the energy**, and starts the costume. A change that is broken off before costs nothing.

Then `DressFall` (`0x006B1C20`) brings the player down to a pose. `Undress` (`0x006B1C00`) is the way back, also when the time is
over. After a change without effects the costume cannot be taken off for 1 second; after one with effects the next can be put
on after 0.25 seconds.

## How strong the hits are

`costumeconfig.exdb` has one row for each character and costume. `costumeRow()` in
[config.h](../../include/game/player/config.h) gives the row in use. A missing column counts as 10 for damage and as 20 seconds
for the time.

| Offset in the row | Column | Used for |
|---|---|---|
| 0x20 | `costume_time` | seconds that the costume lasts |
| 0x24 | `damage_cr1` | the attack while lying |
| 0x28 | `damage_hip1` | "HipDrop", the drop to the ground: the same action in all clothes |
| 0x2C | `damage_jp1` | the attack in the air |
| 0x30 | `damage_jp2` | we found no code that reads it |
| 0x34 to 0x40 | `damage_sp1` to `damage_sp4` | special attacks |
| 0x44, 0x48 | `damage_sp5`, `damage_sp6` | we found no code that reads them |
| 0x4C to 0x54 | `damage_std1` to `damage_std3` | attacks while standing |
| 0x58 | `damage_std4` | we found no code that reads it |

| Costume | Attack | Strength |
|---|---|---|
| Knight | "StandSwing", then "StandSwing2" | `damage_std1`, `damage_std2` |
| | "LieSwing" / "JumpSwing" | `damage_cr1` / `damage_jp1` |
| | "Tornado": the right stick turned round (4 turns), then an explosion | the explosion: its own kind, `knt_exp_s`, `_m` or `_l` after 0.75, 1.5 or 2.5 seconds of spinning |
| Cowboy | pistols: a shot every 8.5 frames, up to 300 units | row `cowboy_bullet` of `w_bullet.exdb` |
| | "PowerShoot": the stick turned 5 times, marks up to 5 enemies | rows `cowboy_laser` and, with no enemy marked, `cowboy_laser_nolock` |
| Ninja | "StandSwing": first, second, further hits | `damage_std1`, `damage_std2`, `damage_std3` |
| | "JumpSwing": the same | `damage_jp1`, `damage_sp1`, `damage_sp2` |
| | "LieSwing" | `damage_cr1` |
| | the two helpers | `damage_sp3` |
| Genie Dancer | "StandSwing" / "LieSwing" / "JumpSwing" | `damage_std1` / `damage_cr1` / `damage_jp1` |
| | the wave that each of them throws | row `mgc_wave` of `w_bullet.exdb` |
| | the genie | `damage_sp1`, for bosses `damage_sp2` |
| Kung-Fu Fighter | "Combo", also while lying: by the number of hits so far | `damage_std1`, then `damage_sp1` to `damage_sp4` |
| | "JumpKick" | `damage_jp1` |
| | "PowerCharge": the stick turned round (4 turns) | for 10 seconds all hits × 1.3725, rounded down |
| Cyber Ace | "ShootLaser" | row `hro_laser` of `w_bullet.exdb`, + `damage_std2` for each jump off a wall, at most `damage_std3` |
| | "Dash", "AirDash" | `damage_sp1` |
| | "Spark": the stick pushed 4 times | always 6 |
| Super Monkey | "Knock" | `damage_std1` |

R3 is the button for catching. The knight (30 units all round), the fighter (25 units all round) and the Cyber Ace catch up to
four monkeys, the cowboy's rifle one, up to 100 units away. The ninja sends the helpers, and the Genie Dancer throws a light ("MonkeyBuster").

Running speeds are not in this table but in `PlayerSettings`: `run.speed.XZ` (77.922 units per second) for everybody,
`run.speedNin.XZ` (106.693) for the ninja, `run.speedHro.XZ` (92.907) for the Cyber Ace with the stick pushed all the way.

## How the code is built

Two objects belong to each costume ([costume_base.h](../../include/game/player/costume_base.h)):

- **`Costume`** (`0x006B1CB8`) is what is worn: the model, the weapon and the clocks. `updateAll` and `preDrawAll` are called for
  every costume and call its own `update` and `preDraw`.
- **`CostumeAction`** (`0x006B1C90`) is what the player does while wearing it: the root of all actions. It deletes its `Costume`
  at its end, so a change of clothes replaces both.

`CostumeAction::begin` runs once and takes the weapon into the hand (`onPutOn`). Then `run` asks in every frame, in this order:

1. Was the player hit or thrown back?
2. If a scene controls the player, the next steps are left out.
3. Is the player on a rope? Then the ninja moves along it; all others slip down when they touch one.
4. Does the player want to look around?
5. Does the costume go away?
6. Which attack does the player want? This is `chooseAttack`, which each costume writes itself.
7. Does the player slip, fall out of the stage or reach a rope?

Step 3 only moves the player. Of the others, the first one that gives a new action ends the list. An action is a `PlayerState`
below the root: a `SwingAction` (a motion that hits between two frames), a `CatchAction` ("Getyou") or a class of its own. It
runs until its `update` returns the next one.

`takeHit` is asked when something hits the player, and can cancel the hit: the knight's shield blocks what can be blocked from
up to 135 degrees to each side, but not during an attack; the fighter throws back shots from the front during a blow, the
Cyber Ace throws them back during "AirDash", and the ninja is safe from the helpers. The cowboy only loses the hat.

| Costume | Table of the `Costume` | Table of the `CostumeAction` |
|---|---|---|
| Fantasy Knight | `0x006B2278` | `0x006B2068` |
| Wild West Kid | `0x006B1D68` | `0x006B1D20` |
| Miracle Ninja | `0x006B2898` | `0x006B2770` |
| Genie Dancer | `0x006B2750` | `0x006B2588` |
| Dragon Kung-Fu Fighter | `0x006B2568` | `0x006B2298` |
| Cyber Ace | `0x006B2020` | `0x006B1E20` |
| Super Monkey | `0x006B1BA0` | `0x006B1B00` |

Parts that several actions share: the place, direction and speed of the player
([mover.cpp](../../src/game/player/mover.cpp), [mover_distance.cpp](../../src/game/player/mover_distance/mover_distance.cpp),
[mover_reset.cpp](../../src/game/player/mover_reset/mover_reset.cpp)), things that fly and bounce
([falling_body.cpp](../../src/game/player/falling_body/falling_body.cpp)), and the state in a vehicle
([riding.cpp](../../src/game/player/riding.cpp)).

## For modders

- Change `costumeconfig.exdb` for damage and time, and `w_bullet.exdb` for shots. The program needs no change.
- Speeds are in `playerSettingTable` (`0x00697658`): 60 settings with their limits and normal values.
- The price of a change is written in two places: `Costume::hasEnergy` and `Costume::takeEnergy`. Change both.
- New attacks begin in `chooseAttack` of the costume.

## Surprises

- The cowboy's guns take nothing from `costumeconfig.exdb`: of all damage columns only `damage_hip1` counts in this costume.
- The end of the costume is asked before the attack: when the time is over, no new attack begins.
- In the fighter's combo it does not matter which blow lands, only how many have landed before. The seven blows are in the table
  `kungfuMoves` (`0x006B23B8`): motion, limb, step, frames that hit, radius. We found no use of the blow with number 5.
- A big item also gives energy while a costume is worn, if the player can carry at least 100.
- The ninja looks like a piece of wood while hiding. The helpers have three lives each, and they are the ones who catch.
- The player can jump on the genie like on a cushion.
