# The Monkey Radar

Sources: [radar.h](../../../include/game/gadgets/radar.h), [radar.cpp](../../../src/game/gadgets/radar.cpp)

The radar (gadget 3, model `gm_b_rad` or `gm_g_rad`) is a lamp in the right hand. The player points it with the right stick. It
finds monkeys, the ways to other areas and a club or net that the player has lost. It has a camera of its own, which
flies to the monkey that was found; a small picture on the screen shows what that camera sees, and with L2 the player looks
through it.

## Three objects

| class | what it is | made | ends |
|---|---|---|---|
| `Radar` | the lamp in the hand; there is one, `theRadar` | with the player's normal clothes (`Radar_create`), also when the player does not own it yet | with the clothes; takes its camera along |
| `RadarScreen` | a second view of the scene, 128 x 128 pixels, drawn into the texture `sarucam`; a part of `Radar` | with it | with it |
| `MonkeyCamera` | the `PlayerState` while the player looks through the camera (original name) | `radar_createAction` | when it returns another state |

## One frame with the radar in the hand

`radar_createAction` is called every frame while the player could do something with the gadget.

1. `Radar::search`. The right stick has to be pushed at least halfway. It does nothing in states that need the stick for
   something else (`STATE_NO_GADGET`), while the player hides (`ACTION_HIDE`, motion `hid_...`), or while the player swims.
2. The objects of the stage put themselves into a table of targets in every frame (`transmitters_add`; the original calls them
   transmitters). An entry (`RadarTarget`) has 0x70 bytes: name, matrix and kind (`TargetKind`):

   | kind | what it is |
   |---|---|
   | 1 | a monkey, also one in a car; only until it is caught |
   | 2 | a monkey that cannot be caught yet: it sits in a robot (joint `mark_saru_position`), or a generator will make it here |
   | 3 | the way to another area (`Transmitter::TYPE_AREA` in the original) |
   | 4 | the club or net that the player has lost |
   | 5 | a second entry of some ways to another area (`Transmitter::TYPE_BANANA`); the radar does not show it |

   Every entry within 20 degrees to each side of the stick's
   direction gets a score; **the lowest wins**:
   `(3 * height part + distance / 3000 + 0.25 * angle part) * weight`. The height part is the difference in height divided by
   the whole range that is allowed, at most 1; the angle part goes from 0 (straight ahead) to 1 (20 degrees beside). The weight
   is 0.25 for a monkey, 0.75 for kind 2 and 1 for the rest.
   The distance has no limit and walls do not count. Only in the stage `tg_rad` (the training for the radar) the target has to
   be nearer than 500 units and not more than 40 units higher or lower, and kind 3 is not shown.
3. The lamp turns to the target (`Radar::attach`), 30 degrees down to 60 degrees up. `Radar::updateSignal` chooses the light and
   the loop sound: blue and `Mech_Saru_Radar_Spin` while it searches, red and `Mech_Saru_Radar_Hakken` with a target. From 1050
   units on the sound gets faster, up to 1.4 times at 50 units.
4. If the target is a monkey that was not found in the frame before, the camera jumps to it: 30 units away, on a side where
   nothing stands in between (`radar_findFreeSide` tries four or five sides, the first one near the direction in which the monkey looks).
5. The small picture (`RadarPicture`, drawn by `RadarPicture_draw`): what the camera sees, moving while the player stands or lies
   still, a still picture with some noise whatever else the player does (walking too); a faint monkey sign behind noise for kinds 2 and
   3; else only noise. The camera's picture comes two frames after the monkey was found, when it has been drawn.

## The view through the camera

L2 opens it (`radar_wantsView`) if a monkey is found at this moment; if not, the buzzer sounds. The player stands still
(`MonkeyCamera::look`), the loop sound plays at 0.35 of its volume. The view ends

- with L2, R1 or R2, but not in the first 15 frames,
- when the monkey is gone from the table or is not of kind 1 any more,
- when another camera has taken over; the picture then goes on to that one.

After that L2 is dead for 10 frames. The scripts of the stage are told which monkey is looked at, and that the view is closed
(`stageCommand_openMonkeyCamera`, `stageCommand_closeMonkeyCamera`).

## Numbers

All numbers of the radar are constants in the program; it does not read a table. The range of 20 degrees, the weights and the
limits of the training stage are in `Radar::search`, the distance of the camera (30 units, 300 for two monkeys) as well.

## What surprised us

- **Two monkeys have settings of their own**: `ape_spa_28` and `ape_spa_29` are looked at from 300 units instead of 30. The
  Japanese version does not have this.
- The number of frames for the small picture is meant to start again with another monkey, but the new name is stored before it
  is compared with the old one. So it never does, and a still picture can go on showing the monkey from before. It starts again
  only when no monkey is found (or the radar is not visible).
- An entry that wins but is not shown (kind 5, or kind 3 in the training stage) hides a monkey with a worse score: the radar then
  finds nothing at all.
- In the Japanese version the player does not lie on after the view, the radar also works while the player hides, and the picture
  stands still while the player lies.
