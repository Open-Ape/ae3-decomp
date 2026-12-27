#include "common.h"

extern f32 D_00697F20;

/* Gives the distance at which sound effects are meant to be heard; nothing calls it. */
f32 sound_getEffectRange(void) {
    return D_00697F20;
}
