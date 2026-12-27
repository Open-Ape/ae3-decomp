#include "common.h"
#include "m2c_macros.h"

M2C_UNK MGSMetalBody_cameraBehindPlayer();
M2C_UNK MGSMetalBody_shakeRandomly(void *, s32, f32);
extern f32 game_pictureTime;
extern f32 D_006FB32C;
extern f32 D_006FB330;
extern f32 D_006FB32C;
extern f32 D_006FB330;

/* Waits until the attack with missiles and cannons is over and lets the robot drive on. */
void MGSMetalBody_stateMissileCannonFinish(void *arg0) {

    M2C_FIELD(arg0, f32 *, 0x23C) = (f32) (M2C_FIELD(arg0, f32 *, 0x23C) + game_pictureTime);
    MGSMetalBody_cameraBehindPlayer(arg0);
    MGSMetalBody_shakeRandomly(arg0, 0x03030303, 0.300000012f);
    if ((M2C_FIELD(arg0, f32 *, 0x258) < 0.0f) && (4.0f < M2C_FIELD(arg0, f32 *, 0x23C))) {
        M2C_FIELD(arg0, f32 *, 0x23C) = 0.0f;
        M2C_FIELD(arg0, s32 *, 0x294) = 0;
        M2C_FIELD(arg0, s32 *, 0x288) = 4;
    }
}
