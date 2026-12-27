# Models: what is drawn, how it moves, how it is lit

Everything with a skeleton or a surface that is not text goes through these files: the figure of a player or an enemy, the
stage, a loose stone, a shadow. The files stand in `src/game/models/`, their headers in `include/game/models/`; each header
begins with what its class is for.

## The classes

| Class | File | What it is |
|---|---|---|
| `Scene`, `SceneManager` | [scene.h](../../include/game/models/scene.h) | All that is drawn together: models, backgrounds, lights, fog, weather, small screens. The stage has the scene `default`; menus make their own. |
| `Model` / `RemoraObjectImpl` | [remora_object.h](../../include/game/models/remora_object.h) | One drawn object: up to several levels of detail (`I3dModel`), a matrix for each node, color, flags. |
| `Animator`, `AnimBlender` | [animator.h](../../include/game/models/animator.h) | Plays motions on a model and mixes one into the next. |
| `Puppet` | [puppet.h](../../include/game/models/puppet.h) | A figure of the game: a model, an animator and what hangs on it, made from one file of settings. This is what an entity holds. |
| `MotionTable`, `MotionEventSlots`, `MonkeyPacks` | [motion_nodes.h](../../include/game/models/motion_nodes.h) | All loaded motions by name and number; the sounds and effects that stand in the events of a motion; single monkeys for menus and mini games. |
| `SceneCamera`, render contexts | [i3d_manager.h](../../include/game/models/i3d_manager.h) | The camera, and the queues of drawing commands. |
| `I3dModel`, `I3dMotion`, `Matrix` | [i3d.h](../../include/game/models/i3d.h) | The data of the graphics library as far as the game touches it. |
| `ClutBlender`, screen models | [clut_blender.h](../../include/game/models/clut_blender.h) | Fades the palette of a texture (a boss that flashes); models in front of a menu. |
| Shadows | [shadow.h](../../include/game/models/shadow.h) | The dark spots on the ground: below a position, where a line meets the ground, or stretched below a line. |
| `Piece`, `PieceEntity`, `AreaPath` | [piece.h](../../include/game/models/piece.h) | Pieces that fly off something that breaks; the way through the areas of a stage. |
| `Package`, `Archive` | [texture_animation.h](../../include/game/models/texture_animation.h) | Files with many resources in one. The same file reads the controllers. |

Names of the executable: `Puppet`, `Animator`, `AnimBlender`, `Scene::...Light`, `Scene::LightManager`, `RemoraObjectImpl`,
`MotNodeStruct`, `I3dManager`, `ClutBlender`, `I3mPosture_s`, `PadRecorder`. All others are ours.

## How a model gets on the screen

1. **The file is loaded.** `PackageReader_addResources` gives textures, models and motions of a package to their managers. They
   are used where they lie; the file has to stay in memory.
2. **The scene is filled.** `scene_loadFiles` goes through the packages of a stage: the models with the option `static`, copies
   (`ops`), lights (`ltb`), occluders, zones, fog and moving textures. Its collision goes into `sceneCollision`.
3. **An entity makes its figure:** a `Puppet`, or a model alone with `Scene_createModel`.
4. **In each frame** the entity moves the animator on and sets the place of the model; `Scene_preDraw` and `Scene_update` move on
   what moves by itself; `SceneManager_draw` draws all scenes.
5. **At the end** `Scene_deleteModel`, or `SceneManager_remove` for the scene with everything in it.

The main loop around it: `i3dManager_beginFrame`, `renderContexts_open`, the game, `i3dManager_endFrame`, `i3dManager_show`.
A render context is a queue; the queues are drawn in the order of their numbers. 0 is the scene, 10 has its color filter and weather,
11 comes after both (semitransparent models of the stage, effects over the whole picture), 13 belongs to menus.

## Settings and tables

Addresses of the NTSC-U version; the names are in `config/symbol_addrs.txt`.

| What | Where |
|---|---|
| Default view: 60 degrees from side to side, from 0.1 to 6000 | `SceneCamera_construct` |
| Camera for the scene of a stage | `D_0064943C` |
| Render object, contexts | `i3dRender` 0064942C, `renderContexts` 00649434 |
| Memory for drawing commands: 0x170000 bytes for each of two frames | `i3dTrash` 00649420 |
| Shadows: 128 can be asked for in a frame, 64 are drawn; none beyond a distance of 400, which a script can change | shadow.cpp |
| Places of the pieces when something breaks | `piece_boxPlaces`, `piece_roundPlaces` |
| A piece: life of 0.5 to 0.75 seconds, falls by 5.4 more in each frame, blinks in the last 12 frames | piece.cpp |
| Order of the buttons | `pads_buttonNumbers` 006ED0C8 |

Options of a model in its package: `start` and `end` (distances), `prio` (order of drawing), `auto_animation`, `anim_tex_...`
(moving textures), `fog`, and for a model of the stage `static`, `bg`, `semitrans`, `lighting`.

## Surprises

- The palette of a `ClutBlender` does not change when the share is exactly 0 or 1: `ClutBlender_flip` then does nothing, and the
  model keeps the palette of the frame before.
- `Package_removeResources` tests for `cl2` twice; the second test, with the option `pictname`, is never reached.
- The list of jobs at the end of a frame (`i3dManager_addJob`) is complete, but nothing in the game uses it.
- `pads_startRecording` and `pads_startPlayback` are left from the development: they write and read two minutes of the first
  controller. The Japanese version does it for both controllers and without a limit.
- Before anything else the program compares the sizes of 36 structs with those of the graphics library
  (`i3d_checkLibrary`) and stops if they differ.
- `ScreenModels` are drawn only while a flag of the game allows it, with a light of their own: white from all sides.
- Six names or groups of stages, and some menus, draw their shadows as flat squares that hang over the edges of the ground:
  whoever starts the picture says so with `shadow_start(1)`. Everywhere else the shadow is cut at the edges.
