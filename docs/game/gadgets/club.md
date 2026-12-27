# What all gadgets have in common

Sources: [gadget.h](../../../include/game/gadgets/gadget.h) (the class `Gadget`), [club.cpp](../../../src/game/gadgets/club.cpp) (its functions).

The player's clothes make one gadget of each kind and keep them all; one of them is in the hand. `Gadget::select` takes it into the hand, `Gadget::deselect` puts it away. Every frame the clothes call `preDraw` and `update` of the gadget in the hand only.

- **preDraw** calls `attach`, with which each gadget puts its model into the hand, and then gives the model its size: 1 if it is shown, else 0, plus `popSize`.
- **pop** makes a gadget spring up or vanish. Appearing: `popSize` begins at -0.5 with a speed of 2.5 per second. Vanishing: it begins at 1.3 with a speed of 0.5, and the model is hidden when it has shrunk to nothing. In between `update` moves it like a spring: the speed loses 12 times the size and then 40 % in each frame, in all versions, so the spring is a little slower with 50 frames per second.
- A gadget that is **lost** (`Gadget::lost`) does nothing of this.
- **interact** and `onInteract` have no known caller: only the weapon of the knight has an `onInteract`, and the clothes never call it.

The short names of the kinds (`clb`, `net`, `rad`, ...) are in the table `D_006971A8`. They are part of the names of the models: `gm_b_clb`, with the girl `gm_g_clb`.

# A lost gadget

Sources: [club.h](../../../include/game/gadgets/club.h), [club.cpp](../../../src/game/gadgets/club.cpp), class `LostGadget`.

The club and the net can get lost. Then a `LostGadget` lies on the ground: the same model with a body of three spheres.

- **Beginning.** `PlayerBody_createDroppedGadget` makes it, `LostGadget::throwTo` gives it its place. `findPlace` goes from the player towards the goal over the polygons on which monkeys walk and takes the point that it reaches, 5 % nearer to the start. Without such a place, or in water, there is no lost gadget, unless the caller of `throwTo` allows any place (`anywhere`): then it lies where it began. In the NTSC-U and PAL versions a wall in the way (4 units over the ground) forbids it as well; the Japanese version, which is older, does not look for one.
- **Flight.** About 1.4 seconds, 30 units high, both by up to 10 % more or less.
- **On the ground.** After 0.75 seconds an effect shows where it is (`fx_ape_emotion_getnet`, `fx_ape_emotion_getbclub`, `fx_ape_emotion_getgclub`).
- **Radar.** While it lies there the Monkey Radar can find it: `preDraw` enters it into the list of `transmitters_add` (`TARGET_LOST_GADGET`), in which `Radar::search` looks.
- **End.** After 1 second the player has it back by coming nearer than 9 units (`PlayerBody_pickUpGadget`). A second condition works from 20 units: the line from 10 units over the player to 5 units over the gadget has to meet something. This is probably for a gadget behind a wall.
- **Memory.** The table of values of the stage (`getStageValues`) has the keys `drop_clb_area`, `drop_clb_position` and `drop_clb_monkey` (`drop_net_...`). So it is still there when the player comes back to the stage: then it is put to its place at once. When a monkey has it, `CostumeAction_restoreLostGadgets` does not make it.

# The Stun Club

Sources: [club.h](../../../include/game/gadgets/club.h), [club.cpp](../../../src/game/gadgets/club.cpp), [Club_updateEnds.cpp](../../../src/game/gadgets/club/Club_updateEnds.cpp).

**`Club`** is the club in the hand. It knows where its two ends are in the world (bones `jnt_shaft1` and `jnt_shaft4`), for the hits and for the trail. It can be stretched: `stretch` 0.3 makes it 30 % longer and 39 % thicker. A swing asks for a size with `stretchTo`, and the club goes there by 30 to 60 % of the way in each frame. The texture `sortOn__clb_beam` moves over it.

## Swings

`club_createSwing` is asked in each frame while the club is in the hand and the player may do something new. All swings are derived from `SwingAction`, a `PlayerState`, see [action.h](../../../include/game/gadgets/action.h).

| Player | State (original name) | Condition | Motion | Hits |
|---|---|---|---|---|
| lies | `ClubLieSwing` (LieSwing) | right stick flicked | `clb_s_lie` | frames 8 to 14, radius 8 |
| is in the air | `ClubJumpSwing` (JumpSwing) | right stick | `jp1_s_atk` | from frame 9 on, radius 8; from frame 13 on 0.8 less in each frame |
| stands | `ClubStandSwing` (StandSwing) | right stick flicked | `clb_s_swinga`, then `clb_s_swingb` | at the marks of the motion, see below |
| stands | the same, whirling | right stick moved to and fro at least four times, or once round | `clb_s_roll1` to `clb_s_roll4` | radius 4, only in the fast motions |

- **The swing on the ground** hits at four places that the motion itself shows: the bones `mark_atk8` to `mark_atk11`, in the frames 9 to 13. The table for 50 frames per second has slightly longer times. The Japanese version has 8.1 to 12.
- **Holding the stick** keeps the club down, for as long as one likes, and the player turns slowly (60 degrees per second) to where it points. Letting it go makes the second swing.
- **Coming down after a swing in the air** with the stick still pushed goes on as a `ClubStandSwing` whose club is down already (`jp1_s_atk2`). If the stick was let go and pushed again in the air, it is a new swing from its beginning.
- **The whirl.** Turning the stick makes the player turn, at most 26 radians (about four turns) per second. The whirl begins with the fast motions 3 and 4 if the stick is already turning. After the stick has been held still, the slow motions 1 and 2 play until the whirl has had full speed for 8.5 frames. Only the fast ones hit. Each fourth turn of the stick gives the whirl a new serial, so that it can hit again. It ends 6.5 frames after the stick is let go, with the motion `clb_s_r3end` or `clb_s_r4end`; its first 6 frames hit as well.

One swing hits one enemy: `ClubHit::onHit` counts `Swing::hitsLeft` down from 1.

## Where the numbers come from

The damage comes from the table `costumeconfig.exdb`, in the row for what the player wears (`costumeRow()`), not from `gmechaconfig.exdb`: `damage_cr1` (`damageCrouch`) lying, `damage_jp1` (`damageJump`) in the air, `damage_std1` (`damageStand[0]`) standing, `damage_sp1` (`damageSpecial[0]`) whirling; `damage_sp3` and `damage_sp4` in the special attacks of `PlayerSomersault_leap` and `PlayerHipDrop_begin`. All others are numbers in the program.

## Two more states

- **`ClubAttack`** (ClubAttck) lets the club hit while another state moves the player (`PlayerHipDrop_begin`, `PlayerSomersault_leap`). It gets the frames, the radius, the damage, and the time after which the same enemy can be hit again.
- **`Reflected`**: a blow was stopped, by a wall or by an enemy whom it does not hurt. `CostumeAction_react` makes it for all gadgets, with 0.2 or 0.25 seconds. The whirl and `ClubAttack` are not thrown back by walls (`HIT_IGNORES_WALLS`), and no swing is after it has hurt somebody. The player is pushed away from the point of the blow, on the ground with the motion `clb_s_flp`, in the air with the motion of the swing running slowly backwards.
