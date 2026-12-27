#ifndef GAME_EFFECTS_GRAPHICS_H
#define GAME_EFFECTS_GRAPHICS_H

/*
 * How the effects draw: every particle ends as one or more quads that are handed to the EffectGraphics. The effects know only
 * this base class; the game gives them its own one, GameEffectGraphics (game_graphics.h), which writes the quads into a packet
 * for the graphics chip.
 */

#include "game/types.h"
#include "game/collision/geometry.h"

struct EffectTexture;

/* A place of a texture in the memory of the graphics chip. */
struct EffectTextureHandle {
    s32 texture;                /* 0x00: its number among all textures of the game */
    s32 slot;                   /* 0x04: its number among those that the effects use (EffectTextures) */
    EffectTexture *owner;   /* 0x08: the texture itself */
};

extern "C" {
simd::Octaword Octaword_fromText(const char *text);
}

/* A picture for particles. All emitters that name it share it (texture.h). */
struct EffectTexture {
    simd::Octaword name;        /* 0x10 */
    s32 users;                  /* 0x30: how many emitters have it; the last one deletes it */
    u8 columns;                 /* 0x34: from the end of its name: with "_UV42" 4 pictures side by side, 2 rows; 0: not given */
    u8 rows;                    /* 0x35 */

    virtual ~EffectTexture() {}
    virtual EffectTextureHandle *handle() = 0;
    /* Gets the picture from the file, unless a texture with this name is loaded already; EFFECT_FAILED if there is none. */
    virtual s32 load(const char *path, const char *name) = 0;
};

/* sizeof is 0x40, but a class below it begins with its own members at 0x38. */

/* The list of the textures that the effects use. */
struct EffectTextures {
    virtual s32 add(s32 texture) = 0;       /* its slot; a new one if it has none yet */
    virtual void remove(s32 texture) = 0;
    virtual bool unknown_08() = 0;          /* the byte D_00635548 */
};

/* What a particle hands to the graphics: four corners, which make two triangles. */
struct EffectQuad {
    simd::Vector *corners;      /* 0x00: 0 and 1 are one edge, 2 and 3 the opposite one */
    EffectTexture *texture;     /* 0x04 */
    const f32 *picture;         /* 0x08: the part of the texture: left, top, right, bottom (0 to 1) */
    s32 colorCount;             /* 0x0C: 1: one color for all; 4: one for each corner */
    simd::Vector *colors;       /* 0x10: red, green, blue, alpha; 1 is the color of the picture itself */
    s32 blendType;              /* 0x14: how it is mixed with the picture behind it: EmitterSettings::blendType, 0 to 9 */
    f32 depthOffset;            /* 0x18: only for one color: moves the depth; the particles give minus their size */
};

struct EffectGraphics {
    Matrix view;                /* 0x10: from the world to the camera */
    Matrix cameraAxes;          /* 0x50: the inverse: the axes and the position of the camera */
    Matrix projection;          /* 0x90 */
    Matrix toScreen;            /* 0xD0: projection * view */
    f32 depthStart, depthEnd;   /* 0x110: used by EffectGraphics_shiftDepth, which moves the depth of all that is drawn */
    s32 drawn;                  /* 0x118: quads drawn since the last begin */

    EffectGraphics();
    virtual ~EffectGraphics();
    /* Called by effects_start and effects_stop; EFFECT_FAILED if it did not work. */
    virtual s32 start() { return 0; }
    virtual s32 stop() { return 0; }
    virtual EffectTextures *textures() { return 0; }
    /* A new texture with this name; its picture is not loaded yet. */
    virtual EffectTexture *makeTexture(const simd::Octaword *) { return 0; }
    /* Before and after the quads of one EffectLayer (emitter.h). */
    virtual void begin(s32) {}
    virtual void end() {}
    virtual void drawQuad(const EffectQuad *quad, const Matrix *world) = 0;
};

/* sizeof is 0x120, but a class below it begins with its own members at 0x11C. */

/* matching device: a place for a name that the compiler does not test for 0. */
struct NamePlace {
    void *at;
    NamePlace(void *place) : at(place) {}
};
inline void *operator new(__SIZE_TYPE__, NamePlace place) { return place.at; }

#endif
