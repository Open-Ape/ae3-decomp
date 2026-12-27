#include "common.h"
#include "m2c_macros.h"

M2C_UNK shield_Machine_dispatch(s32, M2C_UNK);

/* Sends the shield machine to its idle state at startup. */
s32 enemy_Shield_start(s32 arg0, s32 arg1) {
    shield_Machine_dispatch(arg1, 3);
    return 0;
}
