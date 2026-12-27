# Scenes and processes

Sources: [scene.h](../../../include/game/game/scene.h), [scene_process.h](../../../include/game/game/scene_process.h), [scene_switch.cpp](../../../src/game/game/scene_switch.cpp).

**A scene** is what the program does at the moment: the title, an area of a stage, a film, Mesal Gear Solid. Exactly one runs. The main loop (`game_update`) calls
`SceneSwitch_update` once per frame for the only `SceneSwitch` (0x00635530):

1. the first time `begin` of the scene, which loads what it needs;
2. `update` in every frame. It returns 0, or a new scene that shall follow;
3. then `end`. Its answer says whether the old scene can be deleted at once, after the graphics chip has drawn everything, or one frame later.

If the change happens at once, the new scene works in the same frame already. The first scene comes from `startScene_create`.

**Processes.** Most scenes are only a list of processes: the objects, the effects, the pause menu, the sound, ... In each frame the scene goes through its `ProcessList` six
times and calls another method of all processes each time: `begin`, `update`, `draw`, `interact`, `step`, `end`. (In the table of virtual functions `end` is the
second one.) A scene fills the list in `begin` and empties it in `end`; the list does not own the processes.

**For modders.** A scene that wants another one makes it with one of the functions that return a scene (`createStageScene` an area of a stage, `createStageStartScene` the start of a stage, ...) and
returns it from `update`.
