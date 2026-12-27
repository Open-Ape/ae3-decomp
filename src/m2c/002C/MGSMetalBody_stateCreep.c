#include "common.h"
#include "m2c_macros.h"

M2C_UNK MGSMetalBody_shakeRandomly(void *, s32, f32);
M2C_UNK MGSMetalBody_cameraBehindPlayer(void *);

/* Lets the robot come slowly nearer without attacking; no other state leads to it. */
void MGSMetalBody_stateCreep(void *arg0) {
    f32 temp_f0;

    MGSMetalBody_shakeRandomly(arg0, 0x03030303, 0.3f);
    MGSMetalBody_cameraBehindPlayer(arg0);
    if (M2C_FIELD(arg0, f32 *, 0x234) <= 0.0f) {
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x224) + 0.02f;
        M2C_FIELD(arg0, f32 *, 0x224) = temp_f0;
        if (temp_f0 > 100.0f) {
            M2C_FIELD(arg0, f32 *, 0x224) = 100.0f;
        }
    }
}
