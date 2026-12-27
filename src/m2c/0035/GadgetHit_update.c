#include "common.h"
#include "m2c_macros.h"

void *PlayerBody_getMotion(void *);
s32 GadgetHit_isActiveAt(void *, f32);
M2C_UNK GadgetHit_fitToMark(void *);

/* Enables the attack during its motion interval and fits the spheres to a model mark only when one is specified. */
void GadgetHit_update(void *arg0) {
    if (GadgetHit_isActiveAt(arg0, M2C_FIELD(M2C_FIELD(M2C_FIELD(PlayerBody_getMotion(M2C_FIELD(arg0, void **, 0x2C)), void **, 8), void **, 0x148), f32 *, 0x30)) != 0) {
        M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) & ~1);
        if (M2C_FIELD(arg0, s32 *, 0x3C) != 0) {
            GadgetHit_fitToMark(arg0);
        }
        M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 0x20)(arg0);
    } else {
        M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) | 1);
    }
}
