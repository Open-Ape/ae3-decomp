#include "common.h"
#include "m2c_macros.h"

M2C_UNK effects_setHidden(M2C_UNK);
M2C_UNK Scene_setHidden(s32, M2C_UNK);
extern void *D_00693CA8;

/* Switches the radio screen off after a call; the normal scene comes back except in the pause menu. */
void mgsCodecScreen_endCall(void) {
    void *temp_s0;

    temp_s0 = D_00693CA8;
    if (M2C_FIELD(temp_s0, s16 *, 0x29E) != 2) {
        Scene_setHidden(M2C_FIELD(temp_s0, s32 *, 0x294), 0);
    }
    Scene_setHidden(M2C_FIELD(temp_s0, s32 *, 0x290), 1);
    effects_setHidden(0);
    M2C_FIELD(temp_s0, s16 *, 0x29C) = -1;
}
