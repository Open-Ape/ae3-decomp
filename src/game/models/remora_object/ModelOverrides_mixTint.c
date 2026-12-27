/*
 * The ambient light after the tint: a mixture of the light and the color of the tint. share: the part of the color.
 *
 * The function is in a file of its own because it does not match in remora_object.cpp yet. The classes: include/game/models/remora_object.h.
 */
#include "common.h"

typedef float Floats __attribute__((vector_size(16)));

typedef struct {
    u8 unknown_00[4];
    f32 tintShare;
    u8 unknown_08[0x18];
    Floats tintColor;
} ModelOverridesImpl;

typedef struct {
    ModelOverridesImpl *impl;
} ModelOverrides;

Floats ModelOverrides_mixTint(ModelOverrides *self, Floats light)
{
    ModelOverridesImpl *impl = self->impl;
    f32 share = impl->tintShare;
    Floats color = impl->tintColor;

    light = __builtin_mips5900_vmulf(15, light, 1.0f - share, light);
    color = __builtin_mips5900_vmulf(15, color, share, color);
    light = __builtin_mips5900_vadd(15, light, color, light);
    return light;
}
