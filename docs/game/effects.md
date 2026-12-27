# Effects

Fire, smoke, sparks, splashes, light: everything that is made of particles, and a few effects that change the whole picture. The
sources are in `src/game/effects/`, the types in `include/game/effects/`.

## In short

```cpp
simd::Octaword name = Octaword_fromText("fx_com_concentrate");
EffectHandle handle;
effects_playAt(&handle, &name, position);           /* or _playScaled, _playAlong, _playWithMatrix */
...
EffectHandle_stop(&handle, STOP_SOON);              /* lets it end */
```

An effect is found by its name. The caller gets an `EffectHandle`; with it the effect can be moved (`EffectHandle_placement`), tied to a
position or a bone (`EffectHandle_following`), made faster (`EffectHandle_playback`) or removed. A handle of an effect that is gone leads
to a dummy, so nobody has to ask first whether it still plays.

## Two of each thing: descriptions and what runs

| Description, never changed | Runs | Source |
|---|---|---|
| `EffObject`: a whole effect | `RunningEffect` | `effect_data.cpp`, `running_effect.cpp` |
| `Element`: one part of it, with birth time and life | `RunningElement` | `element.cpp` |
| `Emitter`: an element that makes particles | `RunningEmitter` | `emitter.cpp` |
| `SpriteEmitter`: single pictures | `RunningSpriteEmitter`, its particles | `sprite_emitter.cpp` |
| `PolylineEmitter`: lines through the points where a particle has been | `RunningPolylineEmitter` | `polyline_emitter.cpp` |
| `CylinderEmitter`: rings, walls of a cylinder or a cone | `RunningCylinderEmitter` | `cylinder_emitter.cpp` |
| the settings of a particle, in the emitter | `BaseParticle` and its three kinds | `particle.cpp` |

## The life of an effect

1. **Loading.** `effects_loadPacks` reads packs with textures (`eft`) and descriptions (`eff`). `EfxReader` turns the XML text of each
   description into an `EffObject` in the library (`effects_library`). Descriptions are removed in groups (`EffectGroup`): of the whole
   game, of the stage, of the costumes.
2. **Start.** `RunningEffects_play` takes one of 128 slots. Nothing starts if all are in use, the name is unknown or less than 0x4000
   bytes of the main memory are free.
3. **A round** lasts `TotalTime` seconds. Each element starts at its `BirthTime` and ends after its `Life`. `Loop` is the number of
   rounds, `LoopBehav` says how one goes over into the next.
4. **An emitter** makes `BirthRate` particles every `BirthItvl` seconds. A particle draws all its random numbers at its birth; after that
   only its age counts.
5. **In each field** `EffectStep_update` moves everything. `EffectStep_draw` lets the effects follow what they are tied to and draws two
   layers: the effects in the world, and those in front of a fixed camera, for the whole picture.
6. **The end** comes after the last round, with `EffectHandle_stop`, or when the thing it follows is gone. The slot is free at once.

`EffectPlacerEntity` (`placer.cpp`) starts the effects that belong to a stage: every place whose name begins with `fx_`.

Effects outside the picture, or smaller than a thousandth of it, are not drawn. Below `LodThre` they get fewer particles, as far as the
emitter's `LodInfl` says.

## Settings, for those who want to change an effect

A `.efx` file is XML: `EffObject` (name) with `DevInfo` (only for the effects editor), `Common` and any number of `Element`. All times are
seconds, all angles full turns.

| Group | Names | Header |
|---|---|---|
| `Common` | TotalTime, Loop, LoopBehav, Tracker (speed of its time), Scale, Quantize, LodThre, BndSphere, BndOffsY, ForceFront, Dynamic | [effect_data.h](../../include/game/effects/effect_data.h) |
| every element | BirthTime, Life, Mask | [element.h](../../include/game/effects/element.h) |
| every emitter | Pos, Rot, Scale, TexName, TexDivU, TexDivV, BlendType, PtLife, BirthRate, BirthItvl, Angle, PtDist, PtSize, PtColor1, Gravity, PtPosW and more | [emitter.h](../../include/game/effects/emitter.h) |
| the three kinds | PtSize2, PtHeight, PtDiv ...; PtHistory, PtHistStep ... | their own headers |

A value that changes with time has four limits and a curve. `min` to `max` is where the random start lies, `dmin` to `dmax` where the end
lies (with the switch "offset": how far it goes from the start). The curve is one of six functions: `cnst`, `rand`, `line`, `acc`, `decel`,
`parab`. In the text it stands as `line/x/o:`, where the letters switch on time backwards, result backwards and offset.

The names are registered when a description is made: a `ParameterSet` gets one `Parameter` for each value with its address, range, step and
default ([parameter.h](../../include/game/effects/parameter.h)). After reading, the parameters are deleted and only the values stay.

A texture is a file `<name>.tm2`. If its name ends with `_UV42`, it holds an animation of 4 pictures side by side in 2 rows. `BlendType`
0 to 9 are in [texture.h](../../include/game/effects/texture.h) with their original names (Normal, Add, Sub, ...).

## Drawing

- **Sprites** are squares. They face the camera, or with `PtDirectional` they lie flat in the axes of the emitter: rings on the ground. `PtSize` is
  the whole side of a square that faces the camera, but half the side of a flat one.
- **Lines** remember up to 64 places where they have been (`PtHistory`, one every `PtHistStep` + 1 fields) and draw a band of the width `PtSize` through
  them, from `PtColor1` to `PtColor2`. With `PtHistDiv` from 2 on the band is a smooth curve.
- **Rings** are the wall of a cylinder or a cone around the y axis with `PtDiv` sides. The lower edge has `PtSize`, `PtHeight` and `PtColor1`, the upper
  one `PtSize2`, `PtHeight2` and `PtColor2`.

Every particle ends as one or more `EffectQuad` in `EffectGraphics::drawQuad` ([graphics.h](../../include/game/effects/graphics.h)). The
effects know only this base class; the game gives them its own one, `GameEffectGraphics` (`game_graphics.cpp`), through the `EffectHost`.
Quads are compared with the depth of the picture but do not change it. At most 80 textures can be in use at a time.

## Effects without particles

[effect_file.h](../../include/game/effects/effect_file.h). Each of the first three grows and fades within its duration; there is only one
of each at a time.

| Function | What is seen |
|---|---|
| `screenGhost_start` | the last picture, slightly larger, shines through the new one |
| `cameraPunch_start` | the camera jumps towards what it looks at and changes its field of view |
| `screenDarkness_start` | the picture gets darker |
| `screen_flashRed`, `screen_flashWhite` | for one field a color over the whole picture |
| `effects_playFocusLines` | lines that run together in the middle: an effect of particles in front of the fixed camera |

## Snow, rain, mist and lens flares

`weather_and_flares.cpp`. The script of a stage calls `set_scene_eff` with "snow", "rain", "mist" or "lensflare". The particles exist
only in a box in front of the camera and are made anew in each frame by small programs in the vector unit. The settings of snow and mist
are BOX_SIZE, PARTICLE_NUM, SPEED, PARTICLE_SIZE, MIN_POS and MAX_POS; BOX_SIZE has to be set before SPEED. The lens flare finds out how
much of the light is hidden with the graphics chip alone, so a light that is half hidden gives half a flare.

## Switches and numbers

| Name | Address | |
|---|---|---|
| `effects_enabled` | 0x0063D574 | nothing is drawn without it |
| `effects_hidden` | 0x0063D575 | nothing moves or is drawn; the screen of the radio sets it |
| `effects_paused` | 0x0063D576 | only effects with a permission of their own move |
| `effects_playingCount`, `effects_elementCount`, `effects_particleCount` | 0x0063D578, 57C, 580 | how much there is at the moment |
| `effectHeap_first`, `effectHeap_free` | 0x0063D5A8, 5AC | the heap for everything that plays, 0x20000 bytes |

## Surprises

- "Gravity" does not add up over time. It is the distance itself that a particle is pulled away, with a curve.
- "ForceTerm" writes to the same byte as "LoopBehav".
- The reader never looks at the names of the XML attributes, only at their order, and errors in a file are not noted.
- When 80 textures are in use, the next one gets slot 0 and shows a wrong picture instead of an error.
- `screenDarkness_startAtPeak` is right only for a duration of half a second.
- `RunningEffect_stop` with 2 makes an effect endless.
- "PtMoveWhole" of the lines is read from the files, but nothing uses it.
