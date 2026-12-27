#include "common.h"
#include "m2c_macros.h"

M2C_UNK MGSMetalBody_cameraFromBelow();
M2C_UNK MGSMetalBody_shakeRandomly(void *, s32, f32);
extern f32 game_pictureTime;

/* Waits until the missiles are launched and lets the robot drive on. */
void MGSMetalBody_stateMissileFinish(void *arg0) {
    f32 temp_f1;

    MGSMetalBody_cameraFromBelow(arg0);
    MGSMetalBody_shakeRandomly(arg0, 0x03030303, 0.300000012f);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x23C) + game_pictureTime;
    M2C_FIELD(arg0, f32 *, 0x23C) = temp_f1;
    if ((M2C_FIELD(arg0, f32 *, 0x268) < 0.0f) && (2.0f < temp_f1)) {
        M2C_FIELD(arg0, f32 *, 0x23C) = 0.0f;
        M2C_FIELD(arg0, s32 *, 0x294) = 0;
        M2C_FIELD(arg0, s32 *, 0x288) = 4;
    }
}
