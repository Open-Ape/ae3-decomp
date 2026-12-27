# The scene of an area, and "game over"

Sources: [field.h](../../../include/game/game/field.h), [field.cpp](../../../src/game/game/field.cpp), [game_over_menu.h](../../../include/game/game/game_over_menu.h),
[game_over_menu.cpp](../../../src/game/game/field/game_over_menu.cpp). What a scene is: [scene_switch.md](scene_switch.md).

**`FieldScene`** is an area of a stage with everything in it. Each area is a scene of its own, so going through a door ends one and begins the next.

- `createStageScene` makes it for the entry into a stage, `createAreaScene` for a door. `FieldStart` says which area, at which place the player appears
  (`player_spawn_tag`) and whether a stage begins.
- `begin` loads the area: script, music, tables, objects, and gets the list of processes from `stage_load`. For a new stage it calls `playStatus_beginStage`, otherwise
  `playStatus_enterArea`.
- `update` lets all processes go through their six passes. The scripts end the scene with `FieldHandle_setNextScene`: then nothing works any more, and the scene
  waits until all files and sounds are read.
- `FieldScene_restart` starts a new game in the same area without loading it again; nobody sets the flag for it in the finished game.

**`GameOverScene`** follows when the last life is lost. It gives the player the state from the beginning of the stage back (`playStatus_restoreStageStart`) and three
lives, and shows `GameOverMenu`: three monkeys run in a circle around a television with the boy or the girl. What they carry is left to chance: 8 of 10 are
ordinary monkeys, 9 of 10 carry camera, microphone or board, and 1 of 10 has a hat. After a button the player is asked whether he wants to save; then the title follows.

The monkeys run after points that go round a flat circle in four seconds, each turning towards its own point. All numbers are constants in the program.

**Surprising.** The task of the screen is called `TitleScreen` in the game, as if it had been copied from the title.
