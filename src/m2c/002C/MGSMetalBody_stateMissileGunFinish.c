#include "common.h"
#include "m2c_macros.h"

M2C_UNK MGSMetalBody_cameraFromAbove();
M2C_UNK MGSMetalBody_shakeRandomly(void *, s32, f32);
extern f32 game_pictureTime;

/* Waits until the attack with missiles and machine guns is over and lets the robot drive on. */
void MGSMetalBody_stateMissileGunFinish(void *arg0) {

    M2C_FIELD(arg0, f32 *, 0x23C) = (f32) (M2C_FIELD(arg0, f32 *, 0x23C) + game_pictureTime);
    MGSMetalBody_cameraFromAbove(arg0);
    MGSMetalBody_shakeRandomly(arg0, 0x03030303, 0.300000012f);
    if ((M2C_FIELD(arg0, f32 *, 0x248) < 0.0f) && (6.0f < M2C_FIELD(arg0, f32 *, 0x23C))) {
        M2C_FIELD(arg0, f32 *, 0x23C) = 0.0f;
        M2C_FIELD(arg0, s32 *, 0x294) = 0;
        M2C_FIELD(arg0, s32 *, 0x288) = 4;
    }
}
