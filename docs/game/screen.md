# The picture, and what menus are made of

Sources in [src/game/screen](../../src/game/screen), headers in [include/game/screen](../../include/game/screen). Two things are here: how a finished picture comes
to the television, and the parts from which every menu, dialog and display is put together. The menus themselves are elsewhere.

## How a menu works

Nearly every menu of the game follows the same plan. Who has understood it once can read all of them:

1. The menu is a class below **`TaskList`**. A task is a method that is called in every frame and goes through a few steps: come in, wait for a key, go out.
   → [menu_parts](screen/menu_parts.md)
2. It asks **`MenuKeys_get`** for a key. A key that is held repeats itself; the left stick counts as the direction buttons. → [menu_keys](screen/menu_keys.md)
3. A **`CursorGrid`** moves the cursor, **`MenuPointer`** slides the pointer to the chosen entry, **`YesNoAnswers`** asks for a yes or no.
   → [menu_parts](screen/menu_parts.md), [pointer](screen/pointer.md)
4. The pictures are **layouts**: groups of pictures with a motion, made with a tool. A `Layout` plays one; **`LayoutSet`** holds up to 32 of
   them under numbers. → [wipe](screen/wipe.md), [layout_set](screen/layout_set.md)
5. In the end everything is a **`Sprite`** in one of 34 **`SpriteLayer`**s, and the layers are drawn in a fixed order. → [sprite_layer](screen/sprite_layer.md)
6. Their textures are found by name in **`TexDb`**. → [texture_db](screen/texture_db.md)

## The way of the picture

Everything is drawn into one buffer; at the beginning of the next frame it is copied to a second one, which the television shows. That copy is the place where the
picture is changed as a whole, for example mixed with the last one. → [screen](screen/screen.md)

## The pages

| Page | What it is about |
|---|---|
| [screen](screen/screen.md) | the buffers, the copy, half rate, small pictures read back to memory |
| [sprite_layer](screen/sprite_layer.md) | flat pictures in layers; the list of the layers |
| [texture_db](screen/texture_db.md) | textures by name |
| [layout_set](screen/layout_set.md) | animated layouts by number |
| [menu_parts](screen/menu_parts.md) | tasks, cursors, text menus, the music of a menu |
| [menu_keys](screen/menu_keys.md) | the controllers as the menus see them |
| [pointer](screen/pointer.md) | the pointer; yes and no |
| [window](screen/window.md) | windows with a text |
| [subtitle](screen/subtitle.md) | subtitles of films and demos, the credits |
| [memory_card](screen/memory_card.md) | the memory card; functions for the scripts; named places on models |
| [wipe](screen/wipe.md) | the layout itself: how its file is read and played; effects of the film scenes; the wipe between two pictures |
| [screen_shot](screen/screen_shot.md) | pictures of the screen into a file; the sensors of the models |

## Where to change things

- **Another picture in a menu**: it is found by the name of its texture. [texture_db](screen/texture_db.md) says what happens when two have the same name.
- **Which layer is in front**: the table of the layers in [sprite_layer](screen/sprite_layer.md).
- **How fast a held key repeats**: the numbers in `menu_keys.cpp`.
- **Wide screen**: the flags `SPRITE_WIDE_...` keep a sprite from being stretched; without one it is.
- **The picture of the PAL version** has 512 lines instead of 448, see [screen](screen/screen.md).

All original files of this area have been read.
