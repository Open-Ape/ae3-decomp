#ifndef GAME_EFFECTS_GAME_GRAPHICS_H
#define GAME_EFFECTS_GAME_GRAPHICS_H

/*
 * What the game gives to the effects for their drawing: the class that writes quads into a packet for the graphics chip, and
 * the textures. There is one GameEffectGraphics; the host of the effects makes it when the game starts (effects_graphics).
 */

#include "game/effects/graphics.h"
#include "game/effects/emitter.h"

struct GameEffectGraphics;

/* The part of GameEffectGraphics that the textures see. */
struct GameEffectTextures : EffectTextures {
    GameEffectGraphics *graphics;       /* 0x04 */

    GameEffectTextures(GameEffectGraphics *owner) : graphics(owner) {}
    virtual s32 add(s32 texture);
    virtual void remove(s32 texture);
    virtual bool unknown_08();
};

enum { MOST_EFFECT_TEXTURES = 80 };

struct GameEffectGraphics : EffectGraphics {
    GameEffectTextures slots;           /* 0x11C */
    s32 used[MOST_EFFECT_TEXTURES];     /* 0x124: the numbers of the textures that the effects use; 0: free */
    u64 *packet;                        /* 0x264: where the next quad is written; 0: nothing can be drawn */
    s32 textureGroup;                   /* 0x268: the textures of `used` for this packet */
    s32 camera;                         /* 0x26C */
    void *layer;                        /* 0x270: the list of packets; all packets of a layer are drawn together */

    GameEffectGraphics();
    virtual ~GameEffectGraphics() {}
    virtual s32 start();
    virtual s32 stop();
    virtual EffectTextures *textures();
    virtual EffectTexture *makeTexture(const simd::Octaword *name);
    virtual void begin(s32 effectLayer);
    virtual void end();
    virtual void drawQuad(const EffectQuad *quad, const Matrix *world);
};

/* sizeof is 0x280. */

/* A file in memory (heap area). */
struct LoadedFile {
    void *data;                         /* 0x00: 0 if the file could not be read */
    s32 size;
    void *allocator;
};

struct GameEffectTexture : EffectTexture {
    EffectTextureHandle place;          /* 0x38 */
    LoadedFile *file;                   /* 0x44: 0 if the texture was there already, for example from the stage */

    virtual ~GameEffectTexture();
    virtual EffectTextureHandle *handle();
    virtual s32 load(const char *path, const char *name);
};

/* sizeof is 0x50. */

extern "C" {
GameEffectGraphics *GameEffectGraphics_create();
GameEffectTexture *GameEffectTexture_create(const simd::Octaword *name);
/* The slot of a texture: its place in `used`. A new one takes the first free place; 0 if there is none. */
s32 GameEffectGraphics_addTexture(GameEffectGraphics *self, s32 texture);
void GameEffectGraphics_removeTexture(GameEffectGraphics *self, s32 texture);
}

#endif
