#include "common.h"
#include "m2c_macros.h"

M2C_UNK sg2_setTickCount(M2C_UNK);
M2C_UNK Sg2Iop_queueCommand(M2C_UNK, M2C_UNK, s32, M2C_UNK);

/* Has the sound chip initialised completely, once while the sound library starts. */
s32 sg2_initSpuCold(void) {
    sg2_setTickCount(0);
    Sg2Iop_queueCommand(0x11, 0, 0, 0);
    return 0;
}
