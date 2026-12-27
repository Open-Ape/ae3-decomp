#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2Iop_queueCommand(M2C_UNK, M2C_UNK, s32, M2C_UNK);

/* Has the sound chip initialised again without a complete reset, probably; nothing in the game calls it. */
s32 sg2_initSpuHot(void) {
    Sg2Iop_queueCommand(0x11, 1, 0, 0);
    return 0;
}
