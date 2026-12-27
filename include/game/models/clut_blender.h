#ifndef GAME_MODELS_CLUT_BLENDER_H
#define GAME_MODELS_CLUT_BLENDER_H

/*
 * ClutBlender (original name) fades a texture from one palette (CLUT, color lookup table) to another: a boss that flashes
 * when it is hit, a metal that changes its color. The mixed palette is a texture of its own; whoever uses the blender puts it
 * in place of the palette of its model.
 *
 *   blender.initialize("name of the texture", false);
 *   in each frame:  ClutBlender_blendNames(&blender, palette a, palette b, share of b);  ClutBlender_flip(&blender);
 *                   then blender.buffers[blender.current] belongs to the model instead of blender.source
 *
 * It has two buffers, because the graphics chip still reads the one of the last frame while the next one is written.
 *
 * In the same source file stand the screen models: models that menus and tutorials show in front of everything else, with a
 * camera of their own that never moves. It is at (0, 0, 0) and looks along z.
 */

#include "game/types.h"
#include "game/models/i3d.h"

struct Model;

struct ClutBlender {
    struct Buffer {
        u32 *clut;              /* the colors; 0: none */
        s32 texture;            /* its number in the texture manager; negative: none */
    };

    /* 0x00: the table of the virtual functions, which are only the destructors */
    Buffer buffers[2];          /* 0x04 */
    s32 current;                /* 0x14: the one that is written next; after ClutBlender_flip the other one is complete */
    s32 source;                 /* 0x18: number of the texture whose palette is faded */
    bool has256Colors;          /* 0x1C: otherwise 16 */
    bool ready;                 /* 0x1D: initialize was called */
    bool changed;               /* 0x1E: something was written since the last flip */

    ClutBlender();
    virtual ~ClutBlender();
    /* source: name of the texture that will be faded. Does nothing the second time. */
    void initialize(const char *source, bool has256Colors);
};

extern "C" {
/* Mixes two palettes into the current buffer. share: 0 = only a, 1 = only b; outside of that nothing happens. */
void ClutBlender_blend(ClutBlender *self, const void *a, const void *b, f32 share);
void ClutBlender_blendTextures(ClutBlender *self, s32 a, s32 b, f32 share);         /* by the numbers of textures */
void ClutBlender_blendNames(ClutBlender *self, const char *a, const char *b, f32 share);
/* Hands what was written to the graphics chip and changes over to the other buffer. Once in a frame. */
void ClutBlender_flip(ClutBlender *self);

/* Not used by the game: from what the current buffer holds to another palette. */
void ClutBlender_blendTo(ClutBlender *self, const void *b, f32 share);
void ClutBlender_blendToTexture(ClutBlender *self, s32 b, f32 share);
void ClutBlender_blendToName(ClutBlender *self, const char *b, f32 share);
const void *ClutBlender_getSourceClut(ClutBlender *self);

/* ---- Screen models ---- */

/* Makes a model by its name. It is drawn in every frame until it is deleted. */
Model *screenModels_create(const simd::Octaword &name, const Matrix &place);
bool screenModels_delete(Model *model);                 /* false: it is none of them */
void screenModels_deleteAll();                          /* and the light is as at first */
void screenModels_draw();
/* The camera. Only after the first screen model was made. */
void *screenModels_getCamera();

/* The light: at first (1, 1, 1, 1) from all sides and no other. */
void screenModels_setAmbient(u128 color);
void screenModels_setDirectional(u128 direction, u128 color);
void screenModels_resetLight();
}

#endif
