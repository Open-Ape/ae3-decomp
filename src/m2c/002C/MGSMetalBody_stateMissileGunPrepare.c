#include "common.h"
#include "m2c_macros.h"

M2C_UNK MGSMetalBody_cameraFromBelow();
M2C_UNK MGSMetalBody_shakeRandomly(void *, M2C_UNK, f32);
extern f32 game_pictureTime;

/* Lets the camera glide to the view from below before the attack with missiles and then machine guns. */
void MGSMetalBody_stateMissileGunPrepare(void *arg0) {
    f32 temp_f1;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x23C);
    if (temp_f1 == 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x22C) = 0.05f;
    }
    M2C_FIELD(arg0, f32 *, 0x23C) = (f32) (temp_f1 + game_pictureTime);
    MGSMetalBody_cameraFromBelow(arg0);
    MGSMetalBody_shakeRandomly(arg0, 0x03030303, 0.3f);
    if (M2C_FIELD(arg0, f32 *, 0x23C) > 3.0f) {
        M2C_FIELD(arg0, f32 *, 0x23C) = 0.0f;
        M2C_FIELD(arg0, s32 *, 0x288) = 0x1B;
    }
}
