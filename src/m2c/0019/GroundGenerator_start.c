#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_gen_Machine_dispatch(s32, M2C_UNK);

/* Requests Idle when the ground generator's state machine starts. */
s32 GroundGenerator_start(s32 arg0, s32 arg1) {
    zak_gen_Machine_dispatch(arg1, 4);
    return 0;
}
