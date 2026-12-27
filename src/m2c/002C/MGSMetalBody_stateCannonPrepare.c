#include "common.h"
#include "m2c_macros.h"

M2C_UNK MGSMetalBody_cameraBehindPlayer();
M2C_UNK MGSMetalBody_shakeRandomly(void *, s32, f32);
extern f32 game_pictureTime;

/* Waits one second before the cannons throw grenades. */
void MGSMetalBody_stateCannonPrepare(void *arg0) {
    f32 temp_f1;

    MGSMetalBody_cameraBehindPlayer(arg0);
    MGSMetalBody_shakeRandomly(arg0, 0x03030303, 0.300000012f);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x23C) + game_pictureTime;
    M2C_FIELD(arg0, f32 *, 0x23C) = temp_f1;
    if (1.0f < temp_f1) {
        M2C_FIELD(arg0, f32 *, 0x23C) = 0.0f;
        M2C_FIELD(arg0, s32 *, 0x288) = 0xA;
    }
}
