#include "common.h"
#include "m2c_macros.h"

M2C_UNK vab_clearSlot(s32);

/* Frees all 32 sound bank slots when the sound system starts. */
s32 vab_clearAllSlots(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        vab_clearSlot(var_s0);
        var_s0 += 1;
    } while (var_s0 < 0x20);
    return 0;
}
