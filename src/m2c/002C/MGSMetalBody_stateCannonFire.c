#include "common.h"
#include "m2c_macros.h"

M2C_UNK MGSMetalBody_shakeRandomly(void *, s32, f32);
M2C_UNK MGSMetalBody_cameraBehindPlayer(void *);

/* Switches the three cannons on for four seconds, each with its own delay. */
void MGSMetalBody_stateCannonFire(void *arg0) {
    MGSMetalBody_cameraBehindPlayer(arg0);
    MGSMetalBody_shakeRandomly(arg0, 0x03030303, 0.3f);
    M2C_FIELD(arg0, s32 *, 0x23C) = 0;
    M2C_FIELD(arg0, s32 *, 0x288) = 0xB;
    M2C_FIELD(arg0, f32 *, 0x258) = 4.0f;
    M2C_FIELD(arg0, f32 *, 0x25C) = -1.0f;
    M2C_FIELD(arg0, f32 *, 0x260) = 0.2f;
    M2C_FIELD(arg0, f32 *, 0x264) = 0.5f;
}
