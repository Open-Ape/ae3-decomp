#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2Iop_queueCommand(M2C_UNK, M2C_UNK, s32, M2C_UNK);

/* Sets the properties of the digital audio output; the game calls it once at the start, probably to mark it as DVD and
 * copy protected. */
s32 sg2_setSpdifMode(s32 arg0) {
    Sg2Iop_queueCommand(5, 1, arg0, 0);
    return 0;
}
