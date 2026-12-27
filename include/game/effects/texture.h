#ifndef GAME_EFFECTS_TEXTURE_H
#define GAME_EFFECTS_TEXTURE_H

/*
 * The textures of the effects. Every texture is loaded only once: the emitters ask for it by its name
 * (EmitterSettings_loadTexture), and each texture counts how many use it. The files are "<name>.tm2" in the folders of the search
 * path that EfxLibrary_texturePath returns. The classes EffectTexture and EffectGraphics are in graphics.h.
 */

#include "game/effects/list.h"
#include "game/effects/graphics.h"

/* How particles are mixed with the picture behind them (EmitterSettings::blendType). The names are those of blendType_names. */
enum BlendType {
    BLEND_NONE = 0,             /* "NoOpe" */
    BLEND_NORMAL = 1,           /* "Normal" */
    BLEND_ADD = 2,              /* "Add" */
    BLEND_SUBTRACT = 3,         /* "Sub" */
    BLEND_LIGHT = 4,            /* "Light" */
    BLEND_SHADOW = 5,           /* "Shadow" */
    BLEND_ONE_SUB_SELF = 6,     /* "One_SubSelf" */
    BLEND_ONE_SHADOW_SELF = 7,  /* "One_ShadowSelf" */
    BLEND_SUB_SELF_ONE = 8,     /* "SubSelf_One" */
    BLEND_SHADOW_SELF_ONE = 9   /* "ShadowSelf_One" */
};

/* An answer of EffectTexture::load that counts as success. When it comes is not known. */
enum { TEXTURE_LOADED_ANYWAY = 0x8064 };

extern "C" {
extern List<EffectTexture *> effectTextures;

/* Begin and end of the work of the device, together with the list of textures. EFFECT_FAILED if something did not work. */
s32 EffectGraphics_start(EffectGraphics *self);
s32 EffectGraphics_stop(EffectGraphics *self);
/* Begins to draw a layer. */
void EffectGraphics_begin(EffectGraphics *self, s32 layer);
/* Moves everything that is drawn in depth, by a distance in the units of depthStart and depthEnd. */
void EffectGraphics_shiftDepth(EffectGraphics *self, f32 distance);

/* The name of a BlendType, for the editor. */
const char *blendType_name(s32 type);

/* If its name ends with "_UV" and two digits, the first is the number of columns and the second that of the rows. */
void EffectTexture_readDivision(EffectTexture *self, const simd::Octaword *name);
/* Loads "<name>.tm2" from the first folder that has it; EFFECT_FAILED if none has. */
s32 EffectTexture_loadFile(EffectTexture *self, const char *name);

/* The texture with this name for one more user: from the list, or loaded now. 0 if there is no such file. */
EffectTexture *effectTextures_get(const simd::Octaword *name);
/* The opposite. EFFECT_FAILED if the texture is not in the list. */
s32 effectTextures_release(EffectTexture *texture);
EffectTexture *effectTextures_find(const simd::Octaword *name);
s32 effectTextures_add(EffectTexture *texture);
s32 effectTextures_clear();             /* forgets the textures without deleting them */
s32 effectTextures_deleteAll();
}

#endif
