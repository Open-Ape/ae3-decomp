# Layouts, the effects of the film scenes, and the wipe

Sources: [wipe.h](../../../include/game/screen/wipe.h), [wipe.cpp](../../../src/game/screen/wipe.cpp). `Layout` and `LayoutFile` are in [window.h](../../../include/game/screen/window.h), the sprites in [sprite_layer.h](../../../include/game/screen/sprite_layer.h).

The name of the file comes from the texture `ui_wipe`, but most of its functions belong to the layouts.

## Layout

A group of pictures with a motion. All menus and displays are made of them. The file begins with `uis`, the number of its version and the number of its pictures; behind 0x10 bytes follow the pictures (`LayoutPicture`, 0xB8 bytes each) and behind them the lists of keys, each with the name of its picture.

| Call | What it does |
|---|---|
| `LayoutFinder_find` | finds the file by its name in an archive |
| `Layout_setFile` | makes the lists; writes into the file where the keys of each picture are |
| `Layout_createSprites` | makes one sprite for each picture in a layer |
| `Layout_setFlags`, `Layout_clearFlags` | shows or hides them |
| `Layout_setFrame` | once per frame: place, opacity, part of the texture and scale from the motion |
| `Layout_findPictureOrFirst` | the number of a picture; almost all other functions take it |
| `Layout_clear` | deletes the sprites |

Most functions exist twice: for one picture (`Layout_setPictureOpacity`) and for all of them (`Layout_setOpacity`).

## FilmEffect

One object (`filmEffect_getInstance`) for the scenes that tell the story: the layout `fs_eff` in a loop over the picture, and `FilmEffect_drawColor`, one color over the whole screen for one frame.

## The wipe

`SceneWipe_start` begins it with a length of 2 seconds and a random kind. The texture `ui_wipe` covers the screen; its coordinates grow with the exponential function, so the picture in it becomes smaller, and it turns in a way that depends on the kind. In the last tenth of the time `wipe_drawBlack` makes the screen black. Then the ordinary fade takes over (`screenFade_toBlack`). The stage is in `wipe_state` (0x00699D70). The name of the area (`SceneWipe_setArea`) decides from where the hole comes: `wipe_setAreaOffset` has values for `zero`, `travel`, `boss1` to `boss6` and `specter1`.

## What is surprising

- The motion writes into the file in memory: the offsets of a picture and its part of the texture. Two layouts of one file share them.
- `Layout_visitPictures` asks for each picture and does nothing with the answer. Many menus call it.
- `wipe_setAreaOffset` compares with `specter1` twice, probably `specter2` was meant.
- `Layout_findPictureOrFirst` gives the first picture for a wrong name, so a typing error changes the wrong picture instead of stopping.

## Small files

What needs another option or a matching device is still in `src/*/0038` and `src/*/0039` under its new name, with types of its own: the setup and the deletion of a layout, the keys between two frames, the colors, the constructors of `FilmEffect`, the four movements and the drawing of the wipe.
