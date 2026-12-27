# The boss fights

All sources of the bosses are in [src/game/bosses/](../../src/game/bosses/), their classes in
[include/game/bosses/](../../include/game/bosses/). This page says how a fight works, then what each boss does.

## How a fight works

**Beginning.** The script of a stage creates an object with the name of a boss: `white`, `red`, `pink`, `blue`, `yellow`, `specter`,
`goliac`, `goliac2` or `tomouki`. What it gets is a `boss_ManagerCreator`. In its first update it calls
`boss_createManager` ([create.cpp](../../src/game/bosses/create.cpp)), which chooses by the name, and removes itself.

**The manager** (`boss_Manager`, [manager.cpp](../../src/game/bosses/manager.cpp)) lives as long as the stage. Each boss has a class
of its own below it. Its constructor finds the tables all bosses share, allows the enemies of the stage, makes the list of effects and the
debug list; the derived class then creates the boss, his weapons, the manager of his enemies and the cameras. Its update moves the effects on and
reads the debug buttons.

**The boss and everything that belongs to him** is below `boss_bossBase` ([boss_base.h](../../include/game/bosses/boss_base.h)): weapons,
missiles, enemy managers, demos, cameras. Such an object

- is in one *state* at a time (move, threat, shoot, ...) and goes through *steps* within it. A state is one function
  `boss_X_state<Name>`, called in each frame. A step can wait: for a time (`stepDelay`) or for the end of a motion (`awaitedMotion`).
- has a model with motions (`boss_Puppet`) or a piece of scenery, which `preDraw` puts where the object is.
- blinks for a while after a hit (`blinkTime`).
- has up to 16 parts that are updated with it: energy, fades, cameras, pushes.

**Energy, hits, phases.** The boss keeps his energy in a `boss_Energy` and hands each hit to a `boss_DamageMeter`, which decides
whether it only flashes, is a small or a big damage. When the energy falls below a threshold of his table a new phase begins, mostly with a demo or a cut-in
(`boss_Cutin`: the other objects stand still while it plays). Without energy the boss lies down, and the player has to catch him with the net.

**Where numbers come from.** Each boss has tables of his own (`exdb`, read by column name), one row for the first fight and one for the
second (`boss_isRematch`). Energy, damage, distances and weights of attacks stand in tables with the same columns for all bosses.

**Debug buttons**, while the debug functions are switched on (`preference_boss_debug`):

| Buttons | Effect |
|---|---|
| R1 + SQUARE | hits everything except the player with a power of 1000 |
| R1 + CROSS | the same with a power of 10 (not in the Japanese version) |
| R1 + TRIANGLE | leaves the player an energy of 10 and hits them |
| CIRCLE, CROSS, SQUARE, TRIANGLE | what the manager of this boss does with them (`onDebugCircle`, ...); most do nothing |
| L3 | the debug menu of the bosses |

**Surprises.** The base class is called `boss::bossBase` in the American and the European version and `boss::Base` in the Japanese one. The bosses hand
their size to `Entity` as that of the base class (0x130). A boss answers `query("monkey")` like a monkey, unless `boss_hideMonkeyPart` was called: code that looks for ordinary
monkeys does that.

## What all bosses share

Sources: [common_tables.cpp](../../src/game/bosses/common_tables.cpp), [common_vectors.cpp](../../src/game/bosses/common_vectors.cpp),
[common_motion.cpp](../../src/game/bosses/common_motion.cpp), [common_hits.cpp](../../src/game/bosses/common_hits.cpp),
[common_state.cpp](../../src/game/bosses/common_state.cpp), [common_antenna.cpp](../../src/game/bosses/common_antenna.cpp);
all structs are in [boss_common.h](../../include/game/bosses/boss_common.h). In the game this is one file, 0x00105288 to 0x0010C4C0,
with its inline functions at 0x0044D090 to 0x0044E160.

**Tables.** `boss_loadTables` opens four files when a fight begins. The bosses take from them

| file | variable | used by |
|---|---|---|
| `boss_attack_damage.exdb` | `boss_damageTable` 0x00630238 | `boss_makeHit`: kind and power of an attack by its name (`somersault`) |
| `boss_mode_select.exdb` | `boss_modeTable` 0x0063023C | `boss_pickMode`, `boss_pickModeByName`: ten weights in a row, one column is drawn: the next attack |
| `boss_hpTbl.exdb` | `boss_hpTable` 0x00630240 | `boss_getHpLevel`: how badly the boss is hurt, a number from 0 |
| `boss_distance.exdb` | `boss_distanceTable` 0x00630244 | `boss_getDistanceLevel`: how near the player is, 0 is far away |

A boss usually asks for the level of its energy and the level of the distance, computes a row from both and calls `boss_pickMode`.
Other numbers come from `b_GenelalFloatTbl.exdb` (`boss_getGeneralFloat`). To change how a boss fights, change these files.

**Energy.** `boss_Energy_init` takes the energy that was left under the name of the boss (`tomoukiHP`), so that a second attempt goes on
where the first one ended, but with at least 30 % (a boss can switch that minimum off). `boss_Energy_save` writes it when the boss object goes. The lamp on the helmet
(`boss_Lamp`) is blue, below 66 % yellow and below 33 % red.

**A hit on a boss** (`boss_HitReaction_hit`), by its power:

| power | what the boss is told |
|---|---|
| any, while `flinches` is off | effect and damage only |
| below 5 | its action is interrupted |
| 5 to 14 | it flinches |
| 14 and more | it is knocked down |
| within a series (while `addsUp` is on, less than 0.5 s apart) | effect and damage, until the sum is 10 (0x00630258): then it is knocked down |

**A hit by a boss.** `doUpdate` puts requests into a `boss_HitList` (point, line, sphere or capsule; at most 8, not checked), `interact`
sends them out with `boss_HitList_deliver`. The shapes at which a boss itself can be hit are in a `boss_ShapeList` (box, sphere,
capsule), which `doPreDraw` enters in each frame.

**Demos.** An object of the class `boss_DemoEvent` is handed to the request `beginModelEvent`: everything but cameras, player, stage,
bosses and items stops, the player is held, the displays of energy and gadgets vanish, and bars cover the top and the bottom of the
picture. `boss_DemoEvent_end` ends it.
`boss_beginFlagEvent` is the short form that leaves the player alone. The camera follows a motion of the stage
(`boss_Util_MotionCamera`), the sound comes from a stream (`boss_Stream`; a demo waits at most 10 seconds for it).
After a demo `boss_createItems` creates the items of the stage that wait for it (key `after_generate`).

**Cut-ins** (`boss::Cutin`). The picture before a strong attack comes once in a fight, and every time while the player has at most 20
energy (`boss_Cutin_create`). `boss_Cutin_cancel` removes one that has not begun yet.

**Thrown enemies.** `boss_throwEnemy` makes the first missing enemy of a group at the point `<group>_point` of the stage and throws it to
`<group>_target` in a curve (gravity 98).

**The genie** of the player's magician costume. Its clock (`boss_getGenieTime`) is -1 until it dances and then counts from 0 to 10
seconds. A boss within 100 units of it (`boss_isInGenieReach`) has to dance too. Demos switch the genie off and on again.

**The second fight.** `boss_isRematch` is true in the second round of the story (`round2`), in `survival` and in `game_mode` 3; the bosses
take another row of their tables then.

**The antenna** (`boss::Antenna`). After the first victory the antenna `bs_antenna` of the stage is replaced by a model that explodes for 7
seconds, with explosions, smoke and four sounds. The skip button ends it; then the stage is cleared. `boss4` and `boss6` have none.

**Surprises.**

- `boss_getGeneralFloatByName` always looks for the row called `name`, whatever it is asked for (once for `BeamSpeed`).
- `boss_limitLength`, which keeps two bosses in their arenas of 700 and 90 units, is exact only for vectors that are hardly too long.
- `boss_rotateToward` can turn past its target; `boss_rotateTowardAndStop` cannot.
- `boss_Motion_sample` makes and deletes the data of a whole motion for each number that somebody asks for.
- `boss_getScale` always answers 1, 1, 1.
- One effect of the antenna (at 0x1480) is constructed but never started.

## What all bosses share: effects and sounds, models, cameras, pushes, debug menus

### Effects, sounds and shakes ([attachments.cpp](../../src/game/bosses/attachments.cpp), [attachments.h](../../include/game/bosses/attachments.h))

A boss or a weapon has its effects and sounds as members: `boss_Effect` (0xE0 bytes), `boss_Sound` (0x80) and
`boss_CameraShake` (0x4C), all below `boss_Attachment`. Each constructor enters the object in the list `boss_attachments`
(0x00630278), which belongs to the manager of the fight; `boss_Manager_update` and `boss_Manager_preDraw` run through it.

- `boss_Effect_init(effect, owner, name, place, flags)`, then `boss_Attachment_start`, `startAfter(seconds)` or
  `startAfterFrames`; `boss_Attachment_stop` lets it end and `boss_Effect_kill` removes it at once. A delay stands still while the owner is paused (hit stop) and **ends without a start when the owner
  changes its state**: that is how an attack that is broken off loses its later effects.
- `place` says which point it follows: nothing, the owner, or a node of its scenery or model (`boss_Attachment_setNode`).
- The flags link position, direction, scale and matrix of the member with the running effect. With the lower four flags the
  member follows its point in each frame, with the upper four the boss writes it.
- Of all sounds with the flag `shared`, the voices, only one plays at a time (`boss_Sound_shared`, 0x00630270).

### Models with motions: `boss_Puppet` ([camera.cpp](../../src/game/bosses/camera.cpp), [puppet.h](../../include/game/bosses/puppet.h))

The field `model` of a boss. It has a table of motions (`boss_Motion`: name, file, following motion, looped), and all code of
the bosses plays motions by these names. A step of a state that waits for a motion ends when `boss_Puppet_hasPlayed` says so.
If the table names a following motion, it begins by itself; an empty text means the next row.
`boss_Puppet_playPair` plays two motions together, mixed by `pairWeight`, and `boss_Puppet_fadeTo` goes back to a single one.

### Cameras ([camera.cpp](../../src/game/bosses/camera.cpp), [camera.h](../../include/game/bosses/camera.h))

Each fight creates its cameras once (`boss_createCameras...`); a boss switches to one by its name.

| Fight | Cameras |
| --- | --- |
| blue | Duel, CtrlCam, returnFix |
| pink | Fix, near, far, CtrlCam |
| red | RedCamera (twice), CtrlCam, FixCamera, BattleCamera3, BattleCamera2 |
| yellow | Janet, Janet3, Janet2, CtrlCam, battle (twice) |
| white | battle |
| Goliac | LaneCamera1, LaneCamera2, FixCamera, CtrlCam |
| Goliac, second part | CtrlCam, WeakL, WeakR |
| last boss | DemoFixCamera, AttackFixCamera, AttackFixCamera2, BattleCamera, CtrlCam, triAttack; in the stage `specter2` also sp2StartFix |
| antenna | antenna |

- `boss_FixedCamera`: two points of `boss_camera_tbl.exdb`, rows `<name>_cam` and `<name>_ref`.
- `boss_BattleCamera`: moves between two poses in step with the place of the player inside a box. All six points come from the
  same table (`_camMin`, `_camMax`, `_refMin`, `_refMax`, `_posMin`, `_posMax`): to change the view of a fight, change these rows.
- `boss_ControlCamera` (`CtrlCam`): the bosses move it themselves, at once or within a time
  (`boss_ControlCamera_moveEye(point, seconds)`), for close-ups. Only the white boss has none.
- The rest have their numbers in the code: `boss_RedCamera` stays 45 units behind the player and turns towards the boss by at
  most 0.05 radians a frame; `boss_BattleCamera3` moves back by up to 160 units and can shake; `boss_DuelCamera`,
  `boss_JanetCamera` (two curves through three points) and `boss_LaneCamera` (along the motion `sp1_a_cam1_mot_o`) follow
  x and z of the player.
- During the blue and the yellow fight the camera of the player gets other settings: distance, heights and corrections, from
  the first row of `boss_situetion_camera.exdb` (spelled like that; first values in `boss_FightCameraSettings_construct`: distance
  55, height of the camera 27, of the target 16).

### Pushes: `boss_Drag` ([drag.cpp](../../src/game/bosses/drag.cpp))

An object that lives for 0.2 to 2 seconds and pushes the player: `velocity` falls evenly to 0. With mode 2 it puts him at a
place once. It asks the target for its part `force` and lets that do the moving.

### Debug menus ([debug_menu.cpp](../../src/game/bosses/debug_menu.cpp), [debug_menu.h](../../include/game/bosses/debug_menu.h))

They are still in the game. With the debug functions switched on, L3 (bit 0x1000 of the pad word) opens a list of all boss
objects. For each one: state and step with their times, a menu that begins any state or plays any motion by name, times and
weights of the running motions, an ambient light of its own, and the parameters that the class registered
(`boss_DebugMenus_addFloat` and others, eight pages for each object, from the constructors). Below the objects: tests of the
camera of the player and of the effects of this fight. "Frame control" (`boss_debugSpeed`, 0x00630284) stops the bosses, runs single
frames, or lets only one of 2, 4, 8, 16 or 32 frames run. The names of the states in these menus come from `getStateName` of each class.

Surprises: `boss_DebugMenus_copyPage` clones each line twice and never deletes the first clone. Four managers hand over
the name of the boss (`boss_debugMenu_setBossName`), and nothing reads it. The largest float of this processor is 0x7FFFFFFF.

## The blue boss

Sources: [blue.cpp](../../src/game/bosses/blue.cpp) (all 188 functions of the original file),
[blue.h](../../include/game/bosses/blue.h) (classes, states, the table of the fight),
[blue_local.h](../../include/game/bosses/blue_local.h) (what these sources call).

### Two objects take turns

| object | class | where |
|---|---|---|
| `Blue` | `boss_Blue`, 0x21A0 bytes | on his motorcycle in the streets of the stage |
| `Blue2` | `boss_Blue2`, 0xDE0 bytes | on foot at (0, 0, 800), with a gatling gun |

`boss_ManagerBlue_create` creates `Blue` and the manager of the enemies. When a hit takes the energy below the next threshold,
Blue falls from the motorcycle, a demo plays, and `boss_Blue_stateDemo` creates `Blue2` and removes itself. After `duelTime`
seconds `boss_Blue2_stateReturn` creates a new `Blue`. The energy goes from one object to the next under the name `blueHP`; a
new fight begins with at least 30 percent of the maximum. The part of it that is left when a new `Blue` begins chooses the
threshold: `duel0`, `duel1` or `duel2`, so there are at most three duels on foot. Either form can be defeated. Then he lies on
the ground and the net has to catch him.

### On the motorcycle

The stage is a grid of 5 by 5 cells: 9 crossings, 12 streets, 4 blocks between them. In each street `boss_Blue_drive` chooses
the way at its end. Normally it draws with the weights of `boss_BlueField_crossings` (0x0062FEE0, 25 or 50 for each open way).
While he chases the player it takes the open way that brings him nearest.

| state | what he does | goes on to |
|---|---|---|
| 3 move | drives with `moveSpeed` and chooses attacks | dash, or an attack |
| 4 dash | player nearer than `turboOnDistance`: drives with `moveTurbo`, hits do not stop him at first | without stamina brakes at a crossing: 2 of 3 times wait, else move |
| 2 wait | tired, stands for 3 seconds | move |
| 5 turn | the player is far, the camera looks at Blue and nothing is between them (`boss_Blue_shouldTurn`): brakes, shoots once, drives back | the state from before |
| 10 shotgun | 1 or 2 shots, the first after 0.6 seconds, the second 1.5 seconds later | the state from before |
| 12 short shotgun | one shot at double speed, after 0.3 seconds | the same |
| 11 dynamite | holds it 1.5 seconds, throws 1 or 2; **each third attack is the big one**: a cut-in, 4 seconds without damage, three throws, each splits into five | the same |
| 14 small damage | a short motion while he drives on | the state from before |
| 15 big damage | falls; 2 seconds without damage | 80 percent threat, 20 percent escape |
| 6 threat | stands and threatens, hits do not count | counterattack |
| 7 counterattack | chases the player with `moveCounter` for 10 seconds | escape |
| 8 escape | drives with `moveTurbo` for at least 5 seconds to a crossing far from the player, brakes | wait |
| 17, 1 | below the threshold: falls, then the demo | `Blue2` |
| 16, 18 | without energy: defeated, then caught | |

**What decides the next attack** (`boss_Blue_stateMove`, `boss_Blue_stateCounter`). While he moves, he can attack from 0.2
seconds after the beginning of the state on. He needs a free line to the player and a distance between `noramalAttackDistMin`
and `noramalAttackDistMax`. Then one of four weights is drawn: shotgun, short shotgun, dynamite, or one second without an
attack. The weights are a row of the table that all bosses share (behind 0x0063023C, `boss_pickModeByName`): `normal_camin` if he is
within 0.5 radians of the direction of the camera, else `normal_camout`; in the counterattack `counter_camin` and
`counter_camout`, without a condition for the distance, and the next one is drawn as soon as the last one is over. A player on a
block (higher than 50, in a cell with two odd numbers) gets dynamite if nothing else was drawn.

**Weak points.** `boss_DamageMeter` decides: a hit below power 5 only flashes, 5 to 14 is small damage, more is big damage. Hits
less than 0.5 seconds apart are added up (the first one does not count), and 10 together are big damage. In the turn, the threat
and at the beginning of the dash he does not react, in the counterattack only to hits that are added up. Driving into the player
costs 20 (faster than 40 units per second, once per second).

### On foot

Three seconds after the demo he shoots, the first time for 2 seconds, later for 5, a bullet each tenth of a second, up to 4
units beside the point at which he aims. That point follows the player with 4 times the distance and 20 units per second, so
running sideways helps. Then he rests `duelInterval0`, `1` or `2` seconds: in the later duels less. No hit stops him.

### Dynamite

`boss_Dinamite`: gravity 400, radius 2.5, explodes 0.5 seconds after it has come to rest, or at once when somebody hits it. It
bounces with 40 percent of its speed. The height of the throw is 30 to 200 units, more for a distant player. If Blue loses
energy while his last dynamite still exists, for example in his hand, it explodes. The pieces of a big one land up to 10 (one of
them) and up to 80 units beside the player.

### Where the numbers come from

`b_BlueParam.exdb`, struct `boss_BlueParam`: 40 columns, row 1 if one of three switches of the game is on, else row 0. The
values on the disc were not looked at; the header has the ones that the game takes if a column is missing:

| column | default | | column | default |
|---|---|---|---|---|
| `blueHPMax` | 100 | | `moveSpeed`, `moveTurbo`, `moveCounter` | 80, 120, 180 |
| `duel0`, `duel1`, `duel2` | 0.8, 0.5, 0.2 of the energy | | `turboOnDistance` | 50 |
| `duelTime` | 30 s | | `noramalAttackDistMin`, `Max` | 50, 400 |
| `duelInterval0`, `1`, `2` | 4, 3, 2.5 s | | `staminaMax`, `staminaTurbo` | 500, 80 per second |
| `shotGunBullet`, `shotGunDiffusion` | 9, 0.1 | | `turnMinimumDistance` | 120 |

`b_blue_fielddiv_tbl.exdb` holds the borders of the cells. Motions: `boss_Blue_bodyMotions` (0x0062F900), `boss_Blue_gunMotions`
(0x0062FBE0), `boss_Blue_bikeMotions` (0x0062FD60), `boss_Blue2_bodyMotions` (0x0062FA80), `boss_Blue2_gatlingMotions`
(0x0062FB10).

### Enemies

`boss_EnemyManagerBlue` lets the generators `enemy_generator0` to `7` work: each `genintervalTime` seconds, up to `EnemyMax` at
once, always the nearest one within `angleLimit` of the direction of the camera. Enemies more than `angleLimit2` away from it
disappear after `outerTime` seconds, which are added up. None come during the demos.

### Surprises

- Each time he comes back on foot, all crates of the stage are there again (`boss_CrateRestorer_visit`).
- The escape knows only the crossings (2, 0), (0, 2) and (2, 2); the first one stands in the list two times and (4, 2) and (2, 4) are missing.
- The states 9, 13 and 19 have names (reset, short dynamite, demo of the change) but no function.
- `turnAngleLimitPlayer` is compared with a cosine, but its default is 2.5: probably it was an angle once. With that number he also
  turns when the player is in front of him.
- In the counterattack, a player on a block ends it: `boss_Blue_attackPlayerOnBlock` changes the state before the attack is drawn, so
  that after the attack `stateAfterAttack` leads to dynamite and to state 3, not back to state 7.
- The columns `din_...` and `exp_...` are not read by these sources. The dynamite has the same numbers as constants.
- In the Japanese version the base class `boss_bossBase` lies at the beginning of `boss_Blue`, later at 0x10. All fields are moved.

## The pink boss (`pink`)

Sources: [pink.cpp](../../src/game/bosses/pink.cpp), [pink.h](../../include/game/bosses/pink.h) (classes, states, tables). Stage `a_boss4`,
monkey `ape_bs4_00`. `boss_ManagerPink_create` makes the manager, the manager makes `boss_Pink`, and the boss makes its stage
(`boss_GimmickManager`: curtain, four pillars, song, lights, four dancing enemies).

**The song is the clock.** `songTime` is the time of the song `pink_song` in seconds, read in every frame:

| second | what happens |
|---|---|
| 0 | the curtain opens, first half: the boss dances (`PINK_START`, `PINK_DANCE`) |
| 88 | at the end of its dance the boss disappears (`PINK_WAIT_TRANSFORM`) |
| 96 | it comes back and transforms: angry face, dark lights (`PINK_TRANSFORM`) |
| to 140 | second half: attacks |
| 140 to 146 | the last electric attack, without a limit of volleys |
| 146 | `PINK_ENDING`: the boss goes back to its pillars and waits |
| 150 | a wave throws the player off the stage, the curtain closes, and the first half begins again. The health stays |

**First half.** The boss dances at one of the places `pink_stand...`. Half a second after a dance began it may send out three waves that
paralyze (chance 100 in 270). It warps away when the player is nearer than 35 or the genie of the player nearer than 50, and after 49 of 150
dances anyway. Shots do nothing here; they only make it warp. Hits from near count.

**Second half**, `boss_Pink_chooseNextState`: after a hit that makes it stagger, a chase; if the genie is on the stage, the electric attack;
after an electric attack or a chase, back to the pillars; if the last throwing is more than `specialAttackInterval` seconds ago, throwing;
otherwise `boss_Pink_chooseAttack` draws by the weights in the row `Berserk`, never the same state twice.

| attack | what it does | when the boss is open |
|---|---|---|
| chase (`PINK_CHASE`) | flies at the player with 80 per second for up to 3 seconds; ends at a wall, behind the player or when it has hit | never, the barrier is on |
| throwing (`PINK_THROW`) | four pillars rise, four others jump over the stage for 5 seconds (power 20, gravity and speed from the table) | for 5 seconds, beginning soon after the pillars have come down: they still jump then |
| electric (`PINK_ELECTRIC`) | three volleys of six balls (100 units of length per second, radius 5, power 20), a fan of 48 degrees; warps between them | from just before the first shot on |
| laser (`PINK_LASER`) | a ray up to 1000 long for 5 seconds, power 20, follows the player with a delay | during the ray |

**Hits.** While `shielded` is set, the barrier throws the player back (power 5, kind `bash`) and hits everything within 10 units (power 20). It
cannot be hit while it warps. Several hits in one frame do not add up. Power 5 or more makes it stagger, 14 or more makes it fall; hits that follow
within half a second of the last one are added up instead, and a sum of 10 makes it fall. A warp
switches these reactions off until the next dance, throwing or laser; so during the electric attack a hit mostly costs only health. The lamp on its
head is blue, yellow below 66 percent of the health, red below 33. Below 0 it lies on the stage (`PINK_DEFEATED`): in the story the demo
`s008a_b` or `s008a_g` follows; in the three modes in which a boss is fought again (game mode 3, `round2` and `survival`) the player has to catch it with the net.

**Numbers.** `b_PinkParam.exdb` (struct `PinkParam`): row 0 for the story, row 1 for the three other modes. The health is kept under the name `pinkHP`: a fight that
begins with a kept value starts with at least 30 percent. Used are `Pink_hpMax`,
`Pink_ElecWarpDistance`, `specialAttackInterval`, `Object_gravity` and `Object_initilalZVel`; the others (trace speeds, angles, blinking,
`Object_baundRandom`) are read or ignored, but nothing depends on them. All other times and distances stand in the code.

**Tables:** motions `boss_Pink_motions` (0x006305E8, 45 lines) and `boss_Curtain_motions` (0x006308B8), effects `boss_Pink_effectNames`
(0x006308D8), names of the states `boss_Pink_stateNames` (0x006A4620, Japanese).

**The dancing enemies** (`zako0` to `zako3`) get a new dance every 3 seconds. One that the player comes nearer than 30 to stops dancing and fights;
five seconds after its death another one jumps onto the stage.

Surprises:

- The states "heart beam" and "genie dance 1" and two states of the thrown pillars have names or code, but nothing begins them. The same is true for
  the end of the game in `boss_GimmickManager`, the state `LASER_BEGIN` and two states of the lights.
- The volume that `boss_BGMCtrl` fades is never used, and the fade compares a number with itself.
- The dark point light belongs to the group of the bright lights, and the groups of the lights 11 to 15 are garbage (their list was too short).
- At its end a thrown pillar adds its whole height in each frame, so it shoots into the sky.
- An enemy without a point `_target` gets a size that was never set.

## The red monkey (boss5)

Sources: [red.cpp](../../src/game/bosses/red.cpp), [red.h](../../include/game/bosses/red.h) (classes, states, fields) and
[red_parts.h](../../include/game/bosses/red_parts.h) (the members that he shares with the other bosses).

He is fought three times with the same class, in the stages boss5_a, boss5_b and boss5_c; `boss_Red_getStage` reads the last
letter of the stage name. `boss_ManagerRed` creates him and cuts to the camera of the fight. In boss5_d no manager is made, although the
constructor of the boss has a branch for it (he lies there and waits for the net).

**States** (`boss_RedState`; the numbers have the names that the game shows for them, table 0x006A4B80):

| State | What he does |
|---|---|
| 3 wait | stands for 3 seconds and turns to the player. **Every hit now only makes him guard** |
| 4 move | walks sideways, 15 units per second, until the player is near. Hits make him guard as well |
| 5 combo | after a cut-in six blows with the burning staff (0.1 s each, hit `dashAttack`), a last one in a circle (`comboAttack1`, 20 units), then he is dizzy |
| 6 somersault | the answer to a player who is 5 units or more above the ground and hits his guard from within 40 units |
| 7 short attack | one blow after 0.45 s (`shortAttack`, 15 units around the left end of the staff) |
| 8 dash | turns for one second, then dashes twice for 0.15 s. In boss5_c he slides back afterwards |
| 9 fart wave | shoots a `boss_HadouDan` after 1.8 s: 4 units per frame, turns to the player until it has passed. If it hits, state 10 follows |
| 10 fire wave | strikes the ground after 1.7 s: a `boss_FireWave`, 60 units per second, a line up to 40 units long |
| 11 jump | to the place on the edge that is farthest from the player (one of eight); in boss5_c to his end of the bridge. A player near the place where he touches the ground is held |
| 12 fart | leaves a `boss_Fart` that grows to a radius of 26 units in one second. From 80 units on he shoots (9) instead |
| 13, 14 explosion | only if the fart reached the player: he lights it. Within 40 units an explosion (`fireExp`, 30 units), else a fire wave |
| 15 guard | hits only wear down the guard. After its time he farts (player within 40 units) or waits |
| 16 counter | the guard is broken, or a hit made him flinch: he reels |
| 18 down | thrown over, or without energy. He gets up, blinks and jumps away |
| 1, 2 demos | boss5_a and boss5_b: he escapes, a pole and the warp to the next stage appear. boss5_c: he crashes through the wall |
| 19, 20 | waits for the net; is caught, shrinks and is removed after 1.3 s |

**What decides the next state** (`boss_Red_chooseNextState`): first a jump, if the player stands more than 100 units from the middle and within 100 units of him, or in
boss5_c if he is more than 10 units from his end of the bridge (not directly after a jump). Then the combo, as soon as the time since the last one passes the limit in
`b_GenelalFloatTbl.exdb` (row 0, one column for each stage; in boss5_c only above 40 % of the energy). Otherwise the row of the distance
to the player in `boss_mode_select.exdb` is drawn; its columns mean the states 3, 4, 7, 5, 12, 9, 8, 11 (table 0x006BF6C0).

**Numbers** come from `b_RedParam.exdb`, row 0 for the first fight and row 1 for a rematch (`RedParam`; the function at 0x001C26F4 reads
the columns by name): `hpMax`, `guardTimeLimit`, `gurdPointLimit`, `jumpMoveSpeed`, `attackMoveDistance` (each blow of the combo),
`attackMoveDistance2` (the dash), `jumpHeatRadius` (the landing) and so on. `jumpMoveMinDistance` and `gurdHitstop` have no effect.
`releasePoint` says how long the landing, the fart and the fart wave hold the player: each thirtieth of a second and each pressed button
counts one point. The damage of each attack is in `boss_attack_damage.exdb` under the names above.

**How to hurt him**: while he attacks or is dizzy; when he waits or walks a hit is wasted. The guard breaks with one hit of more than 10, or when
`guardStrength` is reached. A player with costume 5 (probably the kung fu fighter) breaks it with the second hit and can stop him six times
in a row before he falls; all others only once.

Other tables: motions 0x00630918 (53, filled when the game starts), the climbing model 0x00630C68, the wall 0x00630C78, effects for
the debug menu 0x00630C88, colors of his lamp in boss5_b 0x006A4A00, camera motions 0x006A4BD8, 0x006A4BE0, 0x006A4BF0.

Surprises: in boss5_a `boss_EnemyManagerRed` throws small enemies (`zak_gnd_chi`) into the fight, always at most one, although the table
has a number for it. The voice for "the player is beaten" asks for an energy below 0, so that it is hardly ever heard. The Japanese version has two debug
buttons: one hits the player with 80, one stops the boss and lets something explode.

## The yellow boss

Sources: [yellow.cpp](../../src/game/bosses/yellow.cpp), [yellow/update.cpp](../../src/game/bosses/yellow/update.cpp) (one function that
needs another compiler option), [yellow.h](../../include/game/bosses/yellow.h). In the game this is one file: 0x00114994 to 0x00114E60 and its
inline functions at 0x0048EB78 to 0x00497D10.

`boss_ManagerYellow_create` makes `boss_Yellow` and `boss_Gimmic`, a block with a button. `boss_Yellow` makes the rest: the wall, the lantern (`boss_FallObjct`),
the gears (`boss_Giar`) and the manager of the enemies. Shuriken (`boss_JanetWeapon`) come and go.

**The arena** goes from x = -115 to 115 and from z = -65 to 75; he stays 10 units inside. He jumps between eight cells (four along x, two along z);
`boss_Yellow_jumpTargets` 0x006C3DB0 lists four targets for each, all at least two of the four columns away. His perch is at x = -210, 50 units high.

**What he does next** (`drawAttack`, the same code in nine states): a row of `boss_mode_select.exdb`, number = 3 × level of his energy + 2 - level of the
distance; its first six columns are the weights of kabuki step, harite, janet, wait, move, jump. When `janetBoot` seconds (20 if the column is
missing) are over since the last janet, janet comes anyway.

| state | what happens |
|---|---|
| 2 wait | 2 seconds, then until the end of the motion |
| 3 move | a step to the side, away from the player, `moveTimeMin` to `moveTimeMax` seconds |
| 4 jump | to a distant cell; on the way down power 20 within 5 units |
| 5 kabuki step | three steps of 0.5 s to the player, up to half of `stepAngle` beside the direction; a shock wave (`yellow_step`) after each |
| 6 harite | aims for `hariteWait` - `haritePredict` seconds, then runs at the player with his palm: power 20. He looks twice where the player is, one frame apart, and aims as far ahead as the player went between |
| 7 janet | cut-in, jump to the perch, seven shuriken at the player, the last two with ropes; the pause between shots and at the end depends on his energy (rows 0 and 1 of `b_GenelalFloatTbl.exdb`). Then back into the arena, and the wall comes out. While the wall moves he draws another attack |
| 8, 9 damage | then always kabuki steps, which hits do not interrupt |
| 10 janet damage | hit on the perch: falls into the arena and lies there for 5 seconds |
| 11 down damage | hit while he lay there: gets up at once |
| 12 defeated | all enemies die, he waits for the net |
| 14 demo | the lantern falls on him |
| 16 weak point | hit at the palm while he aims: then janet |
| 17 caught | is squashed, then turns and becomes thin and high; after 1.3 seconds he is gone |

States 13 and 15 (a test) are never begun. Texts of the states: `boss_Yellow_stateNames` 0x006A5908.

**How to beat him.** While he aims a blow there is a ball of radius 10 before his palm (shape -1): a hit there stops him. Hits on the perch bring him down.
Then the player pushes the block along x, from x = -161; from x = -15 on it goes on by itself, at the speed of the last push. At x = 15 its button
sinks in and the lantern falls: if he lies on the floor, the demo follows and he loses `specialAttackDamage` (50 if the column is missing). If not, it falls for
nothing. The block stays there for 7 seconds and then comes back.

**Numbers.** Everything in `boss_YellowParam` comes from `b_YellowParam.exdb`, row 1 in the second fight. `dmgStackLimit` and `hitStopTime` are read
but never used; `jumpHight`, `JanetJumpHight` and `JanetJumpVelocity` have no effect, because the height and the speed of a jump are worked out from
its time and its gravity. A shuriken hits with 20 within `jwColRadius`. The wall moves 20 units per second; it goes back when the player stands on the floor
of the arena. A new enemy comes every `emRespownTime` seconds while fewer than `emZakoMax` are alive.

**Surprises.** The blow should probably be aimed by what the player does in `haritePredict` seconds, but the step that should wait for them has no
delay: it is one frame, so he aims almost at the player himself. He is beaten only when his energy is below 0, not at 0. In the Japanese version (half a year older) the block does not
go on by itself: there the player has to push it all the way, and it comes back by half a unit in every frame.

## The white boss: the dragon and the monkey in it

Sources: [white.cpp](../../src/game/bosses/white.cpp), [white.h](../../include/game/bosses/white.h). In the game one file, 0x00113FD4 to 0x00114978, with its
inline functions at 0x0048732C to 0x0048EABC.

The fight is against the dragon (`boss::Dragon`). It stands at z = 270 and never moves; the player is in front of it, at a larger z. Its upper part
(`boss_UFO`) is a second model that plays the same motions. The monkey (`boss::White`) appears when the dragon is beaten.
He does not fight: he falls out, is stunned and waits for the net.

**What the dragon does.** `boss_Dragon::doUpdate` runs one function for each state (`boss_DragonState`):

| state | what happens | next |
|---|---|---|
| `DRAGON_WAIT` | he stamps after 2.1 s: the rocks break, the ground pushes the player for 0.2 s, up to four enemies `zak_gnd_knt` and new rocks come | `chooseNextState` |
| `DRAGON_CLOSE_ATTACK` | a punch, power 20, within 40 units of a line of 60 units across the stage, at the dragon | sneeze if the player is near, else `chooseNextState` |
| `DRAGON_FAR_ATTACK` | a ball of fire at the place of the player, power 20 | `chooseNextState` |
| `DRAGON_SNEEZE` | blows the player away; no damage by itself | breath |
| `DRAGON_BREATH` | a laser that swings from side to side in 6.3 s, in 3.1 s below 50 % energy; its bullets push the rocks | overheat |
| `DRAGON_OVERHEAT` | he lies there | `DRAGON_WAIT` |

`boss_Dragon_chooseNextState` takes the sneeze if the last `DRAGON_WAIT` is more than 30 seconds ago (20 below 50 % of the energy, 10 below 25 %). Otherwise
it draws punch, sneeze or fire with `boss_mode_select.exdb`, row 2 if the player is far away, 1 or 0 if he is nearer.

**Weak points.** The two wind-up keys at the sides (`boss_WindUpKey`) open during the breath. A hit on an open key, or on shape 15 while he is
overheated, takes the power of the hit plus 40, ends the breath and leads back to `DRAGON_WAIT`. All other hits bounce off, unless the player
has changed into a costume (0x0064991C is not 0); then they take their own power. In one frame he never loses more than the strongest hit.

**Rocks.** `boss_Rock` hits with a power of 20 while it falls. On the ground each bullet of the breath pushes it away from the dragon; from a push of 20 it glows, and
behind z = 680 it breaks. The next stamp breaks all of them (`boss_rocksBreak`).

**Where the numbers come from**

| file | what |
|---|---|
| `b_white_DragonParam.exdb` | `boss_DragonParam`: energy, shake, rocks, sneeze, fire; row 0 normally, row 1 in the second round of the game, in the mode survival and in `game_mode` 3 (`boss_dragonParam`, 0x00631638) |
| `b_white_DragonWaitTbl.exdb` | seconds of `DRAGON_WAIT` by percent of energy; 5.5 where the table has nothing |
| `b_white_DragonBreathTime.exdb`, `b_white_DragonOverHeatTime.exdb` | the same for the breath and for overheating |
| `b_white_DragonStoneTbl.exdb` | T_00: limit of the energy in percent; T_01 to T_03: weights for three, two and one rock |
| `b_white_DragonStonePutTbl.exdb` | one pattern in each row: T_00 to T_02 the row for each column, T_03 the weight |

The tables of motions are at 0x00631268 (lower part), 0x00631418 (upper part), 0x006315C8 (keys) and 0x006315E8 (monkey).

**Surprises**

- Six states are never begun by this file: both short damage states, two kinds of counterattack, "before clear" and "test".
- Many columns of the parameter table are not read here, among them all that begin with `Laser`; the number of attacks (`attack_num_min`, `attack_num_max`) is drawn and never used.
- `boss_Rock` can fall in from the side, but the distance is drawn between 0 and 0.
- If the player is dead when `DRAGON_DEATH` begins, about two seconds after the last hit, the dragon goes back to `DRAGON_PREPARE` and does nothing any more.

## Goliac, first part (`goliac`)

Sources: [goliac.cpp](../../src/game/bosses/goliac.cpp), [goliac.h](../../include/game/bosses/goliac.h) (classes, states). Stage `sp1_b`: Specter
sits in the head of the large robot. `boss_ManagerGoliac_create` makes the head (`boss_GoliacHead`) and the body (`boss_Goliac`, only lights); the head
makes its two keys (`boss_Weak`) and the two cannons in the floor (`boss_Cannon`). There is no health: the fight is a chain of steps.

1. **The head follows the player** (`GOLIAC_HEAD_FOUND`), level, by `normalTrace0` radians per second and in each frame by the share `normalTrace1` of the rest. It looks at a point that follows the
   player with a delay; when the player is within `findRadius1` of that point and no wall is between, both guns shoot. The pause counts down
   twice in each frame, so it is half of `shotWait`. The cannons (they begin 5 seconds apart) come up, shoot twice, go down and wait for 6 seconds.
2. **Hits stop the head** (`GOLIAC_HEAD_STOPPED`). `b_DamageReactTbl.exdb` says by the power of the hit how many seconds it stands still (they add up) and which of three
   motions it plays. After that it starts again.
3. **The keys** on both sides (boxes of 40 by 25 by 25) go in with one hit of more than 4 of power. They can be hit at any time. The robot's own shots (`goli_cannon`) do nothing to it.
4. **Both keys in**: a demo (`GOLIAC_HEAD_DEMO2`), then the cockpit is open and the head does nothing more (`GOLIAC_HEAD_WEAK`). Any hit there ends the fight.
5. **The end** (`GOLIAC_HEAD_DEMO`): explosions for a second, then `boss_FTDEMO`, the flying turtle, comes with the speech `D_S012_SATORU` or `D_S012_SAYAKA`, and the head
   flies away. When the player touches a box at (-380, -20, 0), the turtle carries them off, and after 5.5 seconds the stage `specter1_c` follows.

| column of `b_GoliacParam.exdb` | if it is missing | used for |
|---|---|---|
| `findRadius1` | 10 | distance at which the head shoots |
| `normalTrace0`, `normalTrace1` | 0.2, 0.01 | turning: radians per second, share per frame |
| `shotWait` | 4 | pause between shots |
| `maxStopTime`, `weakOpenTime`, `weakrotSpeed` | 8, 5, 4 | read, but not used |
| `cannoninterval`, `cannonrotSpeed`, `lasercollRadius`, `lasertraceRate`, `lasertraceRate0` | 6, 0.05, 4, 20, 1 | not read here; the cannons have 6 and 0.05 in the program |

The first row is for the first fight, the second for a fight again. Surprises: a state "laser" has a name but no function; the head also has an interface for a picture
of 256 by 256 from its eyes (`boss_ViewSource`), and nobody was found who asks for it. In the Japanese version the button ends the demo of the turtle from the third
step on, in the others from the fifth. Tables of motions: 0x006302D8 (head), 0x00630398 (cannon), 0x006303E8 (key), 0x00630408 (turtle), 0x00630428 and 0x00630448
(Specter and his chair).

## Tomouki (`tomouki`)

Sources: [tomouki.cpp](../../src/game/bosses/tomouki.cpp), [tomouki.h](../../include/game/bosses/tomouki.h). Stage `boss6`: Tomouki in a robot on two rollers
(`boss_TomoukiTestRobo`, the "test robot" of the original names). The robot has no speed of its own: the two rollers have one each, and `doUpdate` moves it on the arc that they
make. It stays within 700 of the middle.

| state | what it does | how it ends |
|---|---|---|
| `TOMOUKI_RUN` | drives to places at random, 500 from the middle. Player less than 72 degrees from straight ahead: the rifle, two shots a second; otherwise six missiles after each pause of two seconds. When the speeds of both rollers add up to more than 30: runs over a player before it (`BodyAttack`) | after 25 seconds: with more than half of the energy `TOMOUKI_STOP`, otherwise `TOMOUKI_BEAM` |
| `TOMOUKI_STOP` | brakes | after 1.5 seconds: `TOMOUKI_BEAM` |
| `TOMOUKI_BEAM` | behind a barrier, loses no energy; if it did not brake before, it drives on: a cut-in, then `boss_Beam` from the mouth. The energy chooses the motion (row `BeamSpeed` of `b_GenelalFloatTbl.exdb`) and its length (2, 3 or 4 rounds: above 66, above 33 percent, below) | `TOMOUKI_RUN` |
| `TOMOUKI_DAMAGE` | staggers and goes on; a hit **from behind** (within 20 degrees, measured from where the head looks) throws it down. When it stands up again, every hit counts for `damageBlinking` seconds and none makes it stagger | the state before, or `TOMOUKI_RUN` |
| `TOMOUKI_EXPLOSION` | explosions for 4 seconds | the fight is won |

**Only a player in a vehicle can hurt the robot** (state 0x29 of the part `player`); for all others `onHit` plays `COM3_NonDamageL`. Each hit from a vehicle, also during the beam, pushes the robot away for half a second with
10 units per second for each point of power. Below a quarter of the energy small explosions show it. The energy (`hpMax`, 300 if the column is missing) is kept as `tomoukiHP`.

**The missile** (`boss_MissileTomouki`) flies along two curves: up to a height of 500, then down to a random place around the middle between itself and the player: at most half of their distance away from the middle, or 150 if that is more. Two marks on the
floor show where. It hits everything within 40 for 0.3 seconds. **The beam** waits 1.2 seconds, then grows by 8000 units per second up to the first wall and hits at most once in half a second.

| column of `b_TomoukiParam.exdb` | if it is missing |
|---|---|
| `MoveSpeed`, `TurnSpeed` | 200, 100 |
| `damageBlinking` (time after a fall in which every hit counts) | 2 |
| `hpMax` | 300 |
| `missileRiseFirstSpeed`, `missileRiseAccelerator` | 500, 200 |
| `missileDownAccelerator` | -200, read, but without effect on the flight |
| `missileRiseGravity`, `missileDownGravity` | read into fields that nobody uses |

Surprises: no function begins the states "single missile" (8), "backwards" (2) and "moved from outside" (5). The robot has a list for hits that it never uses. Tables: motions
0x006310C8, names of the nine parts 0x00631218, their points on the model 0x00631240.

## Goliac on the pillar (goliac2)

Sources: [goliac2.cpp](../../src/game/bosses/goliac2.cpp), [goliac2.h](../../include/game/bosses/goliac2.h) (classes, states, fields),
[goliac2_parts.h](../../include/game/bosses/goliac2_parts.h) (members that all bosses share) and
[goliac2_local.h](../../include/game/bosses/goliac2_local.h) (helpers of this source).

The large robot climbs a pillar and holds the flying turtle, on which the player stands, in its hand. In spite of its name this fight comes
before the one against the head (`goliac`): its demo is number 010, those of the head are 011 and 012, and it ends with a change to the stage `specter1_b`.

**The fight is a film.** `boss_CameraCtrl` plays the camera motion `sp1_b_ttl_cam_1` (more than 139 seconds). Its time is the clock for everything: motions, sounds, speech and
attacks. The turtle rests at the origin of the world; in each frame all objects of the scene except the player, the fingers and the enemies are moved past
it. `boss_Goliac2_stageToWorld` (0x0072DD10) and `boss_Goliac2_worldToStage` (0x0072DD50) lead from one space to the other.

**States** (`boss_Goliac2State`, names in the table 0x006A4288). The film has phases 0 to 7; row 0 of `b_GenelalFloatTbl.exdb` has the frames (30 per second) at
which they begin. The states with a loop repeat their phase until the player has done what is asked:

| State | What happens | It goes on when |
|---|---|---|
| 1 start | the robot climbs; after 24 seconds the hand takes hold; it hits a player who stands at the edge near the fingers with 20 | phase 0 begins |
| 2 grip | phase 0 in a loop. The three fingers can be hit (also in state 1) | each finger has taken 35 |
| 3 release | phase 1. In its last 10 seconds enemies come | the phase is over |
| 4 right arm | phase 2 in a loop, camera `WeakR`; enemies all the time | the key `mark_zenmaiR` has taken 50 |
| 5 | phase 3. In its last 5 seconds enemies come | the phase is over |
| 6 left arm | phase 4 in a loop, camera `WeakL`; enemies all the time | the key `mark_zenmaiL` has taken 50 |
| 7 | phase 5. The robot flies with its burners; enemies for 6 seconds | the phase is over |
| 8 back | phase 6 in a loop. The flames below the two burners hit with 20 | the key `mark_hip_zenmai` has taken 50 |
| 9 end | phase 7 | the time in row 9 has come; one second later `specter1_b` follows |

The destructor of the robot keeps the state under the name `StageSkip`. When the stage is loaded again, `boss_StartDemo` leaves out the demo and creates the robot
in this state, without the keys that are already broken.

**Attacks** (`boss_AttackTimes` and the four classes below it, `boss_Goliac2_runAttacks`). Each has a row of `b_GenelalFloatTbl.exdb` with times in seconds of the film: begin, end, begin,
end, ... up to a zero. The count only goes forward: a loop of the film does not begin an attack a second time, but one that is running goes on during the loop.

| Row | Attack | While it runs |
|---|---|---|
| 1 | six lasers at the arms (`boss_LaserGoli2`): after one second they grow by 500 units per second; from 50 units on they hit with 10 | until the end |
| 2 to 7 | the cannons, one row for each (`BulletEntity_Goliac2`) | a shot every 0.7 s |
| 8 | missiles (`boss_MissileGoli2`) on a grid of 3 by 3 fields, 20 units apart. Three times (in state 8 four times) a field is drawn that stays empty; the first row counts only at open fingers, so it stays empty in state 8, where the fingers count as closed again. A missile falls 200 units in about one second | every 2.5 s |
| 10 | a `ReturnBulletEntity` from the hole of the arm, only in the states 4 and 6 | every 5 s |

The bullets are rows of `w_bullet.exdb`: `goli2_caonnon0` for the four lower cannons, `goli2_caonnon1` for the two upper ones, `goli2_caonnon2` for these from second 130 on. A
bullet turns to the player as long as he is more than 600 units away and in front of it (within 60 degrees, from second 118 on 90). It aims at a random place 15 units beside him, from
second 118 on at one that is 120 units farther along Z. The aim is 15 units above the player, and the bullet turns there at once.

`boss_Goliac2_runTimeline` has 15 fixed times, written as frames in the source; at nine of them something happens: at 20 s the motion `Catch`, at 50 s `RightDown`, at 81.7 s `LeftDown`, at 99.3 s `Rize2`; at 27.3, 50, 81.7 and 118.3 s
another motion `atk_cube2` to `atk_cube5` for the arms, whose twelve tracks `boss_Goliac2_moveArms` puts on top of the motion of the robot.
`boss_StreamManagerGA2` starts the speech at 4, 24, 37, 53 and 90 s (table 0x006BBAD0). Two hints (`voice04`, `voice05`) come in the states 2 and 4 if the player has done no
damage after 3 seconds; `voice09` follows when the last key is broken. Other than the attacks, the fixed times and the speech do come again when a loop passes them. When the fight
begins in a later state, all fixed times before it are made up for in one frame.

**Enemies**: while they are allowed, one `zak_gnd_aku2` every 3 seconds at the point `zako0_point`, two at a time.

**Surprises**

- The ordinary target `target0` of the robot is the first closed finger, computed from its number: -30, 0 or 30 units to the side.
- `boss_Goliac2_moveArms` stops the game with an endless loop if the motion of the arms ends too early.
- The turtle has names for the states "going up and swinging" and "caught and fixed" but never leaves the first one.
- The table for the speech of the demo has `D_S010_SATORU` for both players.
- One flag (0x0072DDA4) is set at second 108 and read by nobody.
- In the Japanese version the missile is visible while it waits, and the laser hits without a direction.

### Specter

[`src/game/bosses/specter.cpp`](../../src/game/bosses/specter.cpp), [`include/game/bosses/specter.h`](../../include/game/bosses/specter.h) (the classes and
who creates whom). The parts that all bosses share are in [`specter_parts.h`](../../include/game/bosses/specter_parts.h).

The last boss sits in a flying chair. First fight: stage `specter1_c`, with a demo (`boss_StartDemoSP1`) that comes only once (flag `demoSkip`). Second fight:
`specter2_a`, where player and friend first hang in two capsules (`boss_StartDemoSP2`) and a floor whose parts sink (`boss_LiftField`, nine `boss_Floar`). Everything he
does is the same in both.

**What he does next** (`boss_Specter_chooseNextState`). He is either high (`startHight`) or low (`lowHight`).

| he is | next state |
| --- | --- |
| high, `specialAttackTime` seconds since the last throw | `SPECTER_THROW` |
| high | row `HDMG12` of `boss_mode_select.exdb`: down (`SPECTER_GO_LOW`), or by the distance from row `HA20`: `SPECTER_FLY` or `SPECTER_LASER` |
| just come down | by the distance from row `LA20`: `SPECTER_BODY_ATTACK` or `SPECTER_SPLIT` |
| low, attack over | back up (`SPECTER_GO_HIGH`) |

**The attacks**

- `SPECTER_FLY`: `moveContinue` flights of 0.5 to 2 seconds, up to 120 units per second, and a launcher that fires missiles. The last missile of a series comes
  down where the player is, the others 40 units around the player.
- `SPECTER_LASER`: from Z = -180, for `laserContinueTime` seconds, power 20; the beam follows the player with `laserTargetSeekSpeed`. Missiles fall at the same time.
- `SPECTER_THROW`: the big head of Goliac (`bos_goa_head`, damaged in a rematch) falls `throwObjectAttackCount` times with a shock wave. Touching it: power 20.
  Afterwards an item lies in the middle.
- `SPECTER_BODY_ATTACK`: `bodyAttackCount` flights at the player, power 20 along a line of 10 units before him. Then he stands still for 2 seconds.
- `SPECTER_SPLIT`, `SPECTER_DOUBLES`: three `boss_FakeSpecter` go around the place of the player, 60 units away. With 66 % of the energy or more each shoots once, all at
  the same time; from 33 % once, half a second apart; below that three times. The real one has another effect at its chair (`fx_sp2_chair1_m`).
- `SPECTER_EXPLOSION`: after a hit while he lies on the ground: a dome, power 20, that also pushes the player outwards if the distance to the middle is below 100 units.

**When he can be hurt.** While `boss_ShildSp` shows (laser, throw, body attack) nothing hurts him, and shots of the slingshot fly back. A hit makes him fall out of the
chair; he lies there for 3 seconds. Out of the chair only his body counts: the shapes of the chair have numbers from 100. While he is split only a hit on the real
double counts. In the Japanese version he can be hit by its shape number there, later versions pass on -1.

**The floor** (`boss_LiftField`): patterns 1, 2, 3, 4, 5 and again from 1, two seconds after all parts are back. The number that decides between two patterns is 0.4 and never
changes, so after pattern 5 pattern 6 never follows; it can only be drawn at random after an attack for which all parts had to come up. After pattern 2 always 3.
Part 0 and part 4 stay in pattern 6. A part goes up by 4.5 units, down by 30, and back after 4 seconds.

**The capsules**: every 3 seconds an electric shock takes 10 points from the player, six times. Hits with a power of 21 together break the capsule of the player before. If the player
waits too long, Specter begins with the laser; otherwise he begins to fly. When the player is free, the friend flies to the side in the other capsule and stays there. After a lost fight the
friend is there from the beginning (flag `demoEnd`).

**Numbers.** `b_SpecterParam.exdb` (`SpecterParam`, read by `boss_Specter_readParameters`; the columns have their names in the program). `missileModeTime`, `moveSpeed` and `toHigherTime` are
read but not used. The debug menu can change 0x006310B8 (pause of the head above, 1.5 s), 0x006310BC (pause after the body attack, 2 s) and 0x006310C0 (rise of a floor, 4.5 units).

**Surprises**

- The list of state names (0x006A4EF8) has no entry for state 11 (`SPECTER_RETURN`): from there on the debug display shows the name of the next state.
- `boss_Specter_stateGoLow` moves him a second time in each frame, so he arrives after half of `toLowerTime`.
- One sound is started that has never got a name (0x1CA0, before the explosion), and `st_saru_dars_force` gets its name twice.
- The missiles are the ones of Tomouki's robot with other numbers.
