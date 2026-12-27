/* matching device: -fno-schedule-insns preserves the instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"
void MGSMetalBody_cameraFromAbove(void *);
void MGSMetalBody_shakeRandomly(void *, s32, f32);
extern f32 game_pictureTime;

/* Launches missiles and fires the machine guns one and a half seconds later. */
void MGSMetalBody_stateMissileGunFire(void *arg0) {
    f32 temp_f1;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x23C);
    if (temp_f1 == 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x268) = 0.8f;
        M2C_FIELD(arg0, f32 *, 0x26C) = -1.0f;
    }
    M2C_FIELD(arg0, f32 *, 0x23C) = (f32) (temp_f1 + game_pictureTime);
    MGSMetalBody_shakeRandomly(arg0, 0x03030303, 0.3f);
    MGSMetalBody_cameraFromAbove(arg0);
    if (M2C_FIELD(arg0, f32 *, 0x23C) > 1.5f) {
        M2C_FIELD(arg0, f32 *, 0x23C) = 0.0f;
        M2C_FIELD(arg0, f32 *, 0x22C) = 0.2f;
        M2C_FIELD(arg0, f32 *, 0x248) = 5.0f;
        M2C_FIELD(arg0, s32 *, 0x288) = 0x1C;
    }
}
