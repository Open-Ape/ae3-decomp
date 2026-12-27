# Layers of sprites

Sources: [sprite_layer.h](../../../include/game/screen/sprite_layer.h), [sprite_layer.cpp](../../../src/game/screen/sprite_layer.cpp), and two functions in the folder [sprite_layer](../../../src/game/screen/sprite_layer/).

All flat pictures over the scene are sprites: menus, windows, the pictures of a `Layout`, displays, wipes. A `SpriteLayer` holds the textures and the sprites of one menu or display. There are 34 layers with fixed numbers; the table `spriteLayers` is at 0x00650BB0. The class name is from a text of the game.

## The layers

| Number | Name in the game | Draw list |
|---:|---|---:|
| 0 | `LAYER_WIPE`, in front of all others | 0 |
| 1, 2 | `LAYER_WINDOW_0`, `LAYER_WINDOW_1` | 2, 3 |
| 3 to 32 | `LAYER_00` to `LAYER_29` | 4 to 33 |
| 33 | `LAYER_BG`, behind all others | 34 |

The names stand in a table at 0x00650B20 that nothing uses.

## How a menu uses a layer

1. `spriteLayers_create` with the number, the room for textures and the size of the store of sprites. It returns false if the layer exists already.
2. `spriteLayers_addTexture` for each texture, by its name in the data base of the textures.
3. Sprites, in one of two ways:
   - **for one frame**: `spriteLayers_newSprite` takes one from the store. It goes back when the layer has been drawn. The menu repeats this in every frame.
   - **for longer**: `new Sprite`, or an object of a class below it (`FocusSprite` in [menu_parts.h](../../../include/game/screen/menu_parts.h)), with the number of the layer in `link.layer`. A `Layout` does this for its pictures. Many menus also take a sprite from the store and clear `SPRITE_ONE_FRAME`.
4. For each sprite `Sprite_setTexture` with the place that `spriteLayers_findTexture` returns, then `Sprite_setRect` and `Sprite_setPriority`, which makes it visible.
5. `spriteLayers_delete` at the end. It deletes the sprites that are still in the layer as well.

The loop of each part of the game calls `spriteLayers_draw` once per frame. It draws layer 33 first and layer 0 last, and in a layer priority 7 first and priority 0 last.

## Place and size

The place is a part of the screen (0 to 1, `corners`) plus a distance in pixels (`x`, `y`). The picture is scaled around its point `growX`, `growY` and put down with its point `anchorX`, `anchorY` at the place; 0.5 is its middle. Then it is turned around `pivotX`, `pivotY`, which is measured from the place and not from the corner of the picture: to turn it around its middle, use pivot 0.5 with anchor 0, or pivot 0 with anchor 0.5.

On a wide screen the picture is stretched. A sprite with one of the flags `SPRITE_WIDE_LEFT`, `SPRITE_WIDE_CENTER`, `SPRITE_WIDE_RIGHT` is made narrower by 3/4, so that it looks the same as on a normal screen, and keeps to that side.

## What is surprising

- The sprites of the store have no table of virtual functions, because their constructor is never called. With `SPRITE_CALLS_BEFORE` or `SPRITE_CALLS_AFTER` such a sprite would crash the game.
- `spriteLayers_newSprite` marks the sprite as taken at once. Without a call of `Sprite_setPriority` it is neither drawn nor given back.
- Drawing changes the sprite: `tile` and a texture that has moved beyond its edge write new values into `left`, `top`, `right` and `bottom`.
- `TEXTURE_CLAMPED_Y` alone does nothing, because the draw list looks only at the bit for x before it sets both.
- `Sprite_setTexture` with a size expects a texture that is a whole number of times as large. Otherwise it shows a larger part than asked for, and with a size above that of the texture it divides by zero.
- `Sprite_setCorners`, which nobody calls, calculates the height in pixels from the width.
- `spriteLayers_exists`, a function that only asks, clears the table at its first call. `spriteLayers_create` calls it first, so no layer is lost.
- `spriteLayers_draw` begins and ends with calls that carry the name "SPRITE" and a color: probably marks for a display of the times. Both functions are empty in the finished game.
