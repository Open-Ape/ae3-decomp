#ifndef GAME_SCREEN_SPRITE_LAYER_H
#define GAME_SCREEN_SPRITE_LAYER_H

#include "game/types.h"

/*
 * The flat pictures over the scene: menus, windows, the displays of the game, wipes. There are 34 layers, one in front of the
 * other; a menu makes the layer it needs, enters its textures, places sprites in it and deletes the layer when it ends.
 * spriteLayers_draw draws all of them once per frame.
 *
 * There are two ways to use sprites:
 *
 *   for one frame   spriteLayers_newSprite takes one from the store of the layer. It is given back after it has been drawn, and
 *                   the menu makes it anew in the next frame.
 *   for longer      new Sprite, or an object of a class below it. It stays in the layer until it is deleted, or until the layer
 *                   is: the layer deletes what is still in it. The owner writes the number of the layer into link.layer before he
 *                   sets the texture and the priority; without that it is layer 0. The same can be had from the store by
 *                   clearing SPRITE_ONE_FRAME.
 *
 * Places and sizes are parts of the screen: 0, 0 is the upper left corner, 1, 1 the lower right one. The screen has 512 pixels in
 * a row and pictureHeight rows.
 */

/* Numbers of the layers, by the names in the table at 0x00650B20. The first one is in front. */
enum SpriteLayerNumber {
    LAYER_WIPE = 0,
    LAYER_WINDOW_0 = 1,
    LAYER_WINDOW_1 = 2,
    LAYER_00 = 3,               /* and so on up to LAYER_29 = 32 */
    LAYER_BG = 33,
    SPRITE_LAYERS = 34          /* how many there are; for spriteLayers_delete: all of them */
};

/* The order of the sprites in one layer: 0 is in front, 7 is the last one. */
enum SpritePriority {
    SPRITE_PRIORITIES = 8,
    SPRITE_REMOVED = 9          /* for Sprite_setPriority: takes the sprite out of the layer */
};

enum SpriteFlag {
    SPRITE_LINKED = 0x1,        /* in the list of its layer; for a sprite of the store: taken */
    SPRITE_ONE_FRAME = 0x2,     /* taken out of the layer when the layer has been drawn, even if the sprite was not shown */
    SPRITE_SHOWN = 0x4,         /* drawn in every frame */
    SPRITE_SHOWN_ONCE = 0x8,    /* drawn in the next frame; then this flag and SPRITE_SHOWN are cleared */

    SPRITE_FROM_RIGHT = 0x10000,    /* x counts from the right edge to the left */
    SPRITE_FROM_BOTTOM = 0x20000,   /* y counts from the lower edge up */

    /* For the wide screen, which stretches the picture: the sprite and its place become narrower, 3/4, so that it keeps its shape.
     * What fills the whole width then fills 3/4 of it, at the left, in the middle or at the right. Without one of these flags the
     * sprite is stretched. */
    SPRITE_WIDE_LEFT = 0x40000,
    SPRITE_WIDE_CENTER = 0x80000,
    SPRITE_WIDE_RIGHT = 0x100000,
    SPRITE_WIDE = SPRITE_WIDE_LEFT | SPRITE_WIDE_CENTER | SPRITE_WIDE_RIGHT,

    SPRITE_CALLS_BEFORE = 0x10000000,   /* Sprite::beforeDraw is called */
    SPRITE_CALLS_AFTER = 0x20000000,    /* Sprite::afterDraw is called */
    SPRITE_FROM_STORE = 0x40000000      /* set by spriteLayers_newSprite; probably a mark only, nothing here reads it */
};

/* Sprite::blend: how the colors meet those behind. */
enum SpriteBlend {
    BLEND_NORMAL,               /* mixed by the alpha of the sprite */
    BLEND_ADD,
    BLEND_SUBTRACT,
    BLEND_NORMAL_BY_SCREEN,     /* the same three with the alpha that is in the picture on the screen */
    BLEND_ADD_BY_SCREEN,
    BLEND_SUBTRACT_BY_SCREEN
};

/* Sprite::textureMode: what is beyond the edge of the texture. */
enum SpriteTextureMode {
    TEXTURE_REPEATS = 0,        /* 2 and 4 do the same */
    TEXTURE_CLAMPED_X = 1,      /* the last pixels go on to the left and to the right */
    TEXTURE_CLAMPED_Y = 3,      /* probably meant so, but the draw list ignores it: the texture repeats */
    TEXTURE_CLAMPED = 5,
    TEXTURE_NONE = 6            /* plain colors */
};

struct Sprite;

/* A place in the list of a layer. */
struct SpriteLink {
    SpriteLink *previous;       /* 0x00: further in front */
    SpriteLink *next;           /* 0x04: further behind */
    s32 layer;                  /* 0x08: number of the layer */
    Sprite *sprite;             /* 0x0C: 0 for a mark */
};

struct SpritePoint {
    f32 x, y;
};

/*
 * One picture with four corners. It is made larger or smaller and put down with its anchor at its place, then turned around the pivot.
 *
 * The virtual functions are for classes below it. The layer calls only the last two, and only with their flags.
 */
struct Sprite {
    u32 flags;                  /* 0x04 (SpriteFlag) */
    f32 x, y;                   /* 0x08: pixels, added to the place of the first corner */
    SpritePoint corners[4];     /* 0x10: upper left, upper right, lower left, lower right; the last three from the first one */
    f32 anchorX, anchorY;       /* 0x30: the point of the picture that is at its place: 0 the corner, 0.5 the middle */
    f32 scale[3];               /* 0x38: x, y, and one for both; 1 is the size of the picture */
    f32 growX, growY;           /* 0x44: the point of the picture that stays where it is when the scale changes, 0 to 1 */
    f32 rotation[3];            /* 0x4C: around x, y and z, in radians; without perspective */
    f32 pivotX, pivotY;         /* 0x58: the point around which it turns: from its place, in parts of width and height. With
                                 * the anchor at 0 that is a point of the picture (0.5 the middle); else the anchor counts too:
                                 * with anchor 0.5 the picture turns around its middle when the pivot is 0 */
    u16 width, height;          /* 0x60: pixels, without the scale */
    f32 left, top, right, bottom;   /* 0x64: the part of the texture that is shown, 0 to 1 */
    u32 colors[4];              /* 0x74: of the corners: red in the low byte, alpha in the high one, 128 is 1.0 */
    u8 blend;                   /* 0x84 (SpriteBlend) */
    u8 textureMode;             /* 0x85 (SpriteTextureMode) */
    s32 tile;                   /* 0x88: for a texture of many pictures of width * height: the one to show, row by row. Else -1 */
    SpriteLink link;            /* 0x8C */
    s32 texture;                /* 0x9C: its place in the layer (SpriteLayer::textures) */
    u16 textureWidth, textureHeight;    /* 0xA0: pixels */

    Sprite();
    /* Takes it out of its layer. */
    virtual ~Sprite();
    /* For the owner, once per frame; the layer does not call it. FocusSprite uses it. */
    virtual void update() {}
    /* Empty, no caller found. */
    virtual void unknown_0C() {}
    virtual void beforeDraw() {}
    virtual void afterDraw() {}
};

/* sizeof is 0xA4. */

struct TextureSize {
    u16 width, height;          /* pixels */
};

/*
 * One layer. Its list is one chain: a mark for each priority, behind the mark the sprites that have it, and a last mark as the end.
 * It is drawn from the end to the start.
 */
struct SpriteLayer {
    s32 list;                   /* 0x00: number of the draw list (drawList_addQuad) */
    s32 textureCount;           /* 0x04 */
    s32 *textures;              /* 0x08: numbers in the data base of the textures, -1 for a free place */
    TextureSize *textureSizes;  /* 0x0C */
    s32 spriteCount;            /* 0x10 */
    s32 nextSprite;             /* 0x14: where the next search in the store begins */
    Sprite *sprites;            /* 0x18: the store. These sprites have no table of virtual functions: do not set SPRITE_CALLS_... */
    SpriteLink marks[SPRITE_PRIORITIES + 1];    /* 0x1C */

    SpriteLayer(int layer, int textures, int sprites);
    ~SpriteLayer();
    Sprite *findSprite(s32 mask);
    s32 addTexture(const char *name);
    void removeTexture(const char *name);
    s32 findTexture(const char *name);
    void place(s32 priority, Sprite *sprite, u8 inFront);
    void draw();
    void clearList();
};

/* sizeof is 0xAC. */

extern "C" {

/* ---- the layers by their numbers (SpriteLayerNumber). Where a layer does not exist, nothing happens. */

s32 spriteLayers_exists(s32 number);
/* Makes a layer with room for a number of textures and a store of sprites, which can be 0. False if there is one already: then that
 * one stays as it is, and whoever gets false should not delete it. */
b8 spriteLayers_create(s32 number, s32 textures, s32 sprites);
/* Deletes a layer with all its sprites; SPRITE_LAYERS: all layers. */
void spriteLayers_delete(s32 number);
/* Enters a texture by its name unless the layer has it. Returns its place, -1 if there is no such texture or no free place. A name
 * that begins with a dot is a picture of the screen itself, as ".draw". */
s32 spriteLayers_addTexture(s32 number, const char *name);
void spriteLayers_removeTextureAt(s32 number, s32 place);
void spriteLayers_removeTexture(s32 number, const char *name);
/* The place of a texture, for Sprite_setTexture; -1 if the layer does not have it. */
s32 spriteLayers_findTexture(s32 number, const char *name);
/* Takes a sprite from the store of a layer, for one frame. 0 if all are taken. It has to get a texture, a place and a priority;
 * without a priority it is never drawn and never given back. */
Sprite *spriteLayers_newSprite(s32 number);
/* Draws all layers, once per frame. */
void spriteLayers_draw();

/* ---- one sprite */

/* The first values of a sprite; the texture and the size are not touched. */
void Sprite_reset(Sprite *self);
void Sprite_remove(Sprite *self);
/* The place by two opposite corners, in parts of the screen. */
void Sprite_setRect(Sprite *self, f32 left, f32 top, f32 right, f32 bottom);
/* The place of each corner: upper left, upper right, lower left, lower right. */
void Sprite_setCorners(Sprite *self, f32 x0, f32 y0, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3);
/* The texture by its place in the layer, and the size of the sprite in pixels; width -1: that of the texture. With a smaller size
 * the sprite shows the upper left part of the texture, or the tile that is set. The texture has to be a whole number of times as
 * large: the part is 1/2, 1/3, ... of it, rounded to the larger part, and a size above that of the texture divides by zero. */
void Sprite_setTexture(Sprite *self, s32 texture, s32 width, s32 height);
/* Puts the sprite into its layer, or changes its order there (SpritePriority). inFront: before the others of this priority, not
 * behind them. */
void Sprite_setPriority(Sprite *self, s32 priority, u8 inFront);

}

#endif
