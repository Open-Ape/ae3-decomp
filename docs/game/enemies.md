# The enemies

Sources: [src/game/enemies/](../../src/game/enemies/), classes: [include/game/enemies/](../../include/game/enemies/). This page covers what all
enemies share: how one is made, its states, its small jobs, how it finds its way, and who sends more of them.

## The life of an enemy

**Beginning.** A stage script, the manager of the enemies or a producer creates an object of the class `Enemy` with the name of a type.
`EnemyEntity_create` ([create/EnemyEntity_create.cpp](../../src/game/enemies/create/EnemyEntity_create.cpp)) chooses the C++ class:

| Type | Class | Process (original name) | States |
|---|---|---|---|
| `zak_gen_nrm`, `zak_gen_sky` | producers on the ground and in the air | Generator | `gen_states.h` |
| `zak_zou_nrm`, `zak_zou_man` | elephants, with a gun (Gunpod) on the back | Elephant | `elephant_states.h`, `gunpod_states.h` |
| `zak_pow_nrm` | walking machine that a monkey drives | PowerLoader | `pow_states.h` |
| `zak_shi_nrm` | robot with an electric shield | ShieldRobot, Shield | `shi_states.h`, `shield_states.h` |
| `zak_btk_nrm`, `_hlm`, `_bak` | pigs | Butanko | `btk_states.h` |
| `zak_dro_yel`, `_gre`, `_red` | thieves | Thief | `dro_states.h` |
| `zak_kiz_cam`, `zak_kiz_lgt` | flying cameras | Camera | `kiz_cam_states.h` |
| `zak_srb_nrm` | robot of a monkey | MonkeyRobot | `srb_states.h` |
| `zak_ape_ufo` | monkey in a flying saucer | MonkeyUfo | `ufo_states.h` |
| `base` | enemy with the settings of `zak_sky_nrm` ([sky.h](../../include/game/enemies/sky.h)) | Base | `sky_states.h` |
| every other name, `zak_gnd_...` | enemies on foot ([ground_enemy.h](../../include/game/enemies/ground_enemy.h)) | Behavior | `gnd_states.h` |
| `manager` | no enemy: creates enemies at points of the stage | | |
| `test` | no enemy: shows a picture | | |

**The object** ([enemy_entity.h](../../include/game/enemies/enemy_entity.h)) does nearly nothing. It holds a state machine and the *process*, which has all the
data, and hands each call of the world (`interact`, `update`, `preDraw`, a hit, a touch) on to the process.
The script sets options by their names (`GEN_PARAM`, `TARGET`, ...) through a *part* of the object, then calls `start`.

**Settings.** Each type has a row of 0x260 bytes in `enemyprof.exdb`; its columns are the fields of `EnemyProfile`
([settings.h](../../include/game/enemies/settings.h)): models, motions, energy, speeds, distances. `enemyconf.exdb`, `enemyimpact.exdb` and `genprof.exdb` hold the
rest. To change an enemy, change these files. The first enemy loads the tables, the last one frees them (`enemyResources_use`, `enemyResources_release`).

**End.** The state Destruction plays the last motion and lets items fall; then the process kills the entity.

**Who knows them.** Enemies below the class `EnemyEntity` stand in one list (`enemy_next`, `enemy_getCount`). The producers, elephants, cameras, `zak_srb_nrm` and
`zak_ape_ufo` are not in it. Hits from other enemies, monkeys and shots of monkeys do not count for an enemy (`enemy_isHurtBy`).

**Options of the enemies on foot** ([ground_enemy.cpp](../../src/game/enemies/ground_enemy.cpp)): `appearance_type`, `leave_type`, `walk_velocity`, `jump_stride`,
`enter_stride`, `ambush_type`, `TARGET`, `AMBUSH_NAV`, `FIT_HEIGHT`, `MONKEY`, `ROOT_TAG`, `LEADER`, `MODEL`. The first one that changes a setting gives the enemy its own
copy of the row. An enemy called `enemy_noname` (made by the manager) goes away by itself after 3 seconds more than 300 units away and out of sight.

## States

The state machines come from a generator: the developers drew a chart, and a program wrote the classes. So there is one namespace for each enemy, always built in the same way,
explained in [state_machine.h](../../include/game/enemies/state_machine.h). A state is an object without data; it says which function of the
process runs in each frame, and which state follows an event. The names of all states and events are original: they stand in the tables of a log
(0x006A81F8 to 0x006A8620) that prints nothing in the finished game. Only those of the gun, the rider and `hit_level` are ours.

Each machine has two functions of its own, `enter` and `dispatch`, in `<enemy>_machine.cpp`:

| Machine | `enter` | Machine | `enter` | Machine | `enter` |
|---|---|---|---|---|---|
| `zak_sky_nrm` | 0x001727D8 | `zak_zou` | 0x00180BB4 | `zak_ape_ufo` | 0x001891A4 |
| `zak_gnd` | 0x0017C27C | `zak_gen` | 0x00182C30 | `zak_pow` | 0x0018941C |
| `zak_btk` | 0x0017C4F4 | `gunpod` | 0x00182EA8 | `shield` | 0x00189694 |
| `zak_kiz` | 0x0017C76C | `monkey_rider` | 0x00188CB4 | `zak_shi` | 0x0018990C |
| `hit_level` | 0x0018093C | `zak_srb_nrm` | 0x00188F2C | `zak_dro` | 0x0018BC64 |

`dispatch` follows 0x120 bytes behind `enter`. `hit_level` runs beside the states of an enemy that a monkey rides. It adds up the hits and decides whether the enemy
flinches or falls.

## Actions

What a process does over several frames it gives to *actions* ([action.h](../../include/game/enemies/action.h),
[actions.cpp](../../src/game/enemies/actions.cpp)). Each has a small machine with the states Idle and Busy and the events `request`, `complete` and `cancel`,
and a listener that hears of its start and end.

| Action | What it does |
|---|---|
| `Timer` | waits; with `repeats` 0 it never ends |
| `Move` | walks to a target that a guide gives in each frame, over when near or when its time is up |
| `Jump` | a parabola; the time follows from height and gravity |
| `Anim` | plays a motion; its signals are `ONESHOT` (the end) and `SE name volume` (a sound) |
| `Flash` | 7 colours in 11 frames |
| `Vibration`, `Spin`, `LookAt` | shake, turn, face something |
| `Knockback` | is pushed back; ends only when the enemy stands upright again |

Beside them: [clut_animation](../../src/game/enemies/clut_animation.cpp) changes the colour tables of a model, [zenmai](../../src/game/enemies/zenmai.cpp) is the
wind-up key on the back (it falls off after a last hit from behind, and the items then come from there),
[warp_effect](../../src/game/enemies/warp_effect.cpp) the hole through which new enemies come, and
[genie_watcher](../../src/game/enemies/genie_watcher.cpp) lets enemies dance with the genie.

## Finding the way

The files `navigation_*` keep an enemy on a mesh of triangles (`navGraph_enemies`). It asks for a place, and gets the one it may take.

- `NavWalker` for the enemies on foot, `NavMover` for most others, `NavFlyer` for the type `base`. A listener hears of edges and changed triangles.
- `SightSensor` sees a target in a field of view (`vis_angle`, `vis_range`, `alert_range`): seen after a delay, lost at once.
- `CurvePath` is a curve through points, for `zak_gen_sky`. `SpeedCurve` speeds up, stays steady and brakes.
- `SoftTriangle` and `SoftBall` are bodies held together by distances: broken pieces, thrown enemies.

## More enemies

**The manager** ([manager.cpp](../../src/game/enemies/manager.cpp)) creates enemies at the stage points that a script gives it. With a row of `genprof.exdb`
it takes the nearest point that the camera sees and that is less than 800 away, opens a warp light there and lets the enemy out. The column
`generation_type` is one character: placed, with a motion, or thrown in. Without a row it takes the nearest point 80 to 800 away, at most 8 enemies at once.

**A producer** ([generator.cpp](../../src/game/enemies/generator.cpp)) decides by lot when to make a group of 1 to 10 enemies (`generation_probability`, `plural_probability1` to `10`),
waits `generation_cycle` between them and `lottery_cycle` after the last one. It throws each as a `ThrownEnemy`, a ball that rolls through the air; where it lands the real enemy appears.

## Surprises

- The type `base` is a finished enemy with the settings of `zak_sky_nrm`. In spite of that name it does not fly: all its movements are level, and it is put on the ground
  wherever that is near. Its energy is always 10000.
- If the first lottery after `boot` gives nothing, a producer makes nothing until the next `boot`. A request makes it stop after each group from then on.
- `SoftTriangle_collide` checks one edge twice and one never; `NavFlyer_move` keeps old walls after a change of the triangle. Both look like slips.
- The first random number for the landing place of a thrown enemy is thrown away.
- The Japanese version lacks two transitions: the shield cannot be destroyed in Idle, and the enemies on foot do not go from Hover to Idle.
- Columns that nobody reads in the manager: `alert_range`, `jump_stride`, `enemy_min` and all probabilities.
