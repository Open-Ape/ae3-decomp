#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_gen_Machine_dispatch(s32, M2C_UNK);

/* Requests a return to Idle when the generation animation completes. */
void SkyGenerator_GenerationAnimContinuation_run(s32 arg0, s32 arg1, s32 arg2) {
    zak_gen_Machine_dispatch(arg2, 4);
}
