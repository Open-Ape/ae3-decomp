# The screen before a stage

Sources: [stage_start.cpp](../../../src/game/game/stage_start.cpp), [stage_start.h](../../../include/game/game/stage_start.h), and two functions
that need a compiler option of their own in [stage_start/](../../../src/game/game/stage_start)

After the player has chosen a stage, he floats in front of the camera while a panel says what is to be done: how many monkeys are to be
caught, which boss waits, which time is to be beaten. The scene is a `StageStartScene` (table of virtual functions at `0x006AE2A8`), made by
`createStageStartScene(area, mode)`. When it ends, it makes the scene of the stage itself with `createStageScene`.

## Life of the scene

`begin` notes the stage in the values of the game (`stage_last_entered`, `next_stage_choice`, and `stage_progress_entered` if it is the newest one),
loads the pictures from `/etc/norma`, chooses and makes the panels, starts the music `j_2`, and last asks for the files of the stage, which are read
while the screen is seen. `update` runs the list of the processes: frame begin, models, `StageStartMenu`, effects, frame end. `StageStartMenu::draw`
runs the present step:

| Step | What happens | Next |
|---|---|---|
| `stageStart_moveCameraIn` | the wipe opens, the camera draws back until the player is in the picture | when 99.8 % of the way are done |
| `stageStart_waitForButton` | waits for CIRCLE, CROSS or START (only START has a sound) | after a button or 8 seconds |
| `stageStart_warp` | the panels fade out, the player flies away, the wipe closes, the music fades | when the wipe is closed |
| `stageStart_beginEnd`, `stageStart_waitForEnd` | 26 frames behind the wipe | |
| `stageStart_finish` | sets `stageStart_hasEnded`; `update` returns the next scene | |

## Which panel

The name of the stage gives `stageStart_title`, and the mode decides about the rest:

| Mode | Panels |
|---|---|
| normal | by the title: `NormaPanel` or `ClearedPanel` (normal stages), `BossPanel` (`boss1` to `boss5`), `TomoPanel` (`boss6`), `SpecterPanel` (`specter...`). In the survival game `stageStart_survivalPanel` as well |
| time attack | the same, always with the `NormaPanel` in place of the `ClearedPanel`, and `stageStart_timeAttackPanel`: best time and the time for the next better medal |
| film | only `stageStart_freePlayPanel` |

A normal stage shows the `NormaPanel` if it is the newest stage, or if none of its monkeys has been caught yet. In the stages `tomo` and `space`
the `SpecterPanel` is shown while they are the newest stage.

A panel is a group of layouts with a motion each. The first one, the title that comes in, plays once; then the second takes its place. The lists
of the layouts are at `0x006AE338` (normal), `0x006AE348` (cleared), `0x006AE358` (Specter), `0x006AE370` (Tomo) and `0x006AE380` to `0x006AE3C0` (white,
blue, yellow, pink, red).

The number on the `NormaPanel` is what is still missing: in the newest stage `norma` from [the table of the stages](world_info.md) less the monkeys that
are caught, in earlier stages all monkeys less the caught ones. The time attack shows `trialNorma`; the times of the medals from
`trialGold`, `trialSilver`, `trialBronze`.

## Surprising

- The steps work while the scene is drawn, not in the pass `step`.
- `stageStart_moveCameraIn` places the player twice in each frame, so his two angles run twice as fast there. Nothing seems to read them.
- Several things are made and never used: an object of one byte, two static places in `stageStart_warp`, a speed that grows by 6 % in each frame,
  a second Specter title (8).
- The opacity of the numbers begins at 0.001 and grows by 8.6 % in each frame: it needs 84 frames. It stops growing when the title has come in.
- `Actor_startMotion` lies among the inline functions of this file, but the monkeys use it too.
