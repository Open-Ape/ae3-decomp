/*
 * TextureSwap::TextureSwap(const TextureSwap &): copies one of the exchanged textures of a model. TextureSwap stands in
 * remora_object.cpp.
 */
#include "common.h"

typedef struct {
    u128 materialLow;
    u128 materialHigh;
    s32 texture;
    s32 other;
    s32 target;
    s32 level;
    u8 disabled;
} TextureSwap;

void TextureSwap_construct_copy(TextureSwap *self, const TextureSwap *source)
{
    /* matching device: disable both scheduling passes to preserve the interleaved copy order. */
    u128 materialLow = source->materialLow;
    u8 disabled = source->disabled;
    self->materialLow = materialLow;
    s32 texture = source->texture;
    u128 materialHigh = source->materialHigh;
    s32 other = source->other;
    s32 target = source->target;
    s32 level = source->level;
    self->disabled = disabled;
    self->materialHigh = materialHigh;
    self->texture = texture;
    self->other = other;
    self->target = target;
    self->level = level;
}
