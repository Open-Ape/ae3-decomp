#include "common.h"
#include "m2c_macros.h"

M2C_UNK MGSMetalBody_cameraFromAbove();
M2C_UNK MGSMetalBody_shakeRandomly(void *, s32, f32);

/* Switches the machine guns on for five seconds. */
void MGSMetalBody_stateGunFire(void *arg0) {

    MGSMetalBody_cameraFromAbove(arg0);
    MGSMetalBody_shakeRandomly(arg0, 0x03030303, 0.300000012f);
    M2C_FIELD(arg0, s32 *, 0x23C) = 0;
    M2C_FIELD(arg0, s32 *, 0x288) = 8;
    M2C_FIELD(arg0, f32 *, 0x248) = (f32) 5.0f;
}
