#ifndef SPRITE_LAYER_H
#define SPRITE_LAYER_H

/* The layers of flat pictures over the scene, for C and C++. The name SpriteLayer is from the game's own debug text
   "SpriteLayer::SpriteLayer(int, int, int)" at 0x006EE548. The other names are inferred from func_0052028C, which draws
   a layer. */

#include "common.h"

/* The exception specification of the constructor. A file that makes a layer defines it as throw(). */
#ifndef SPRITE_LAYER_THROWS
#define SPRITE_LAYER_THROWS
#endif

typedef struct Sprite Sprite;

typedef struct SpriteLink {
    struct SpriteLink *prev, *next;
    s32 layer;
    Sprite *owner; /* null for the marks in the list of a layer */
} SpriteLink;

struct Sprite {
    void *table;
    s32 flags;
    u8 pad08[0x84]; /* place, size, colours */
    SpriteLink link;
    s32 image; /* place of the texture in SpriteLayer::ids */
    u16 imageWidth, imageHeight;
};

typedef struct TextureSize {
    u16 width, height;
} TextureSize;

typedef struct SpriteLayer {
    s32 list; /* number of the draw list */
    s32 count;
    s32 *ids; /* the textures that the sprites use, -1 for a free place */
    TextureSize *sizes;
    s32 spriteCount;
    s32 nextSprite; /* where the search for a free sprite goes on */
    Sprite *sprites;
    SpriteLink links[9]; /* the sprites that are shown: one list, with a mark before each priority */

#ifdef __cplusplus
    SpriteLayer(int layer, int textures, int sprites) SPRITE_LAYER_THROWS;
#endif
} SpriteLayer;

#endif
