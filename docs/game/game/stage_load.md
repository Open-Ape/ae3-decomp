# What an area needs, and what runs in every frame

Sources: [stage_load.cpp](../../../src/game/game/stage_load.cpp), [stage_load.h](../../../include/game/game/stage_load.h),
[scene_process.h](../../../include/game/game/scene_process.h), [volume_source.h](../../../include/game/collision/volume_source.h)

When the player enters an area (one map of a stage), the scene of the field reads its files and then calls `area_load` and
`area_addProcesses`; the objects of the area are made after that. When the player leaves, it removes the objects and calls `area_unload`.

## area_load

It takes the files from the folder of the area and makes, in this order:

| What | File | Kept in |
|---|---|---|
| the sticks, the collision world, the world of the sensors | | `stickInputs`, `collisionWorld`, `0x0064AE00` |
| the placeholders: named places | `placeholder` | `0x00649D60` |
| the volumes: water, lava, places to fall down | (placeholders `vol...`) | `0x006490C0`, `placeholderVolumes` |
| the group of the models with the name `default` | | |
| three graphs of the ways: monkeys, enemies, one more | `navigation` | `0x00647B80` |
| the sequences of actions of the monkeys | `actionseq` | `0x00696C80` |
| the list of the monkeys | `monkeydb` | `0x0064968C` |
| menus and displays, or the state of Mesal Gear Solid | | |
| the cameras, the table of the objects, the transmitters | | `EntityTable`, `transmitters_instance` |
| the texts of the monkeys | `monkeytext`, or `monkeytext_` and the language | |

`area_unload` takes it all away, roughly in the opposite order.

## The passes of a frame

A `SceneProcess` is a part of the game with six methods. The scene has a list of them (`ProcessList`, [scene_switch.md](scene_switch.md)) and goes through the whole list once for
each method:

| Pass | Section in the time measurement | What happens |
|---|---|---|
| `begin` | `fieldProc` | |
| `update` | `update` | everything says where it is; `Entity::preDraw` |
| `draw` | `draw` | |
| `interact` | `interact` | the objects act on each other: hits, pushes; `Entity::interact` |
| `step` | `step` | everything goes on by one frame; `Entity::update`, menus |
| `end` | | |

`area_addProcesses` gives the order within a pass: `FieldFrameBegin`, lights and weather, course of the stage, models, pictures of the
monkeys, films, data of demos, pause menu, choice of the costume, display, all objects (`EntityTable`), cameras, effects, the drawing of the ropes ("trap render"), `FieldFrameEnd`.
So the cameras see where the objects of the same frame are.

The first and the last one frame each pass. `FieldFrameBegin` empties the collision worlds and the transmitters before `update`,
and reads the sticks before `step`. `FieldFrameEnd` builds the search trees after `update`, and after `draw` it adds the shadows and the
pictures for debugging. So a search during `interact` or `step` finds the objects where the `update` of the same frame has put them.

## Surprising

- The drawing comes before the step: a frame shows what the step of the frame before has calculated.
- The time measurement is still called everywhere, but its functions are empty (`0x0024B820`, `0x0024B828`, `0x0024B830`).
- Six areas get another way to draw the shadows, by a list of names in the code: `toyhouse_d`, `tomo_j`, `space_a`, `space_b`,
  `space_g`, `specter2_a`.
- The preference `my:photo_mode` keeps the game from dropping pictures when it is too slow. The same holds while a recorded
  demo (`capture/playdemo/demo%d.rec`) runs, probably so that it goes the same way each time. The Japanese version has neither.
- The pictures for debugging depend on switches at `0x006354E0` to `0x006354F8`, which are read from the file of the preferences.
  `0x006354E0` (none) and `0x006354E1` (some without their own switch) stand above the others; in a version for developers, probably, SELECT changes them (`preference_update`).
- The display of energy and lives draws itself in its `step`, not in `draw`.
- A file in `navigation` with an unknown name overwrites the third graph: the last comparison is made, but its answer is not used.
