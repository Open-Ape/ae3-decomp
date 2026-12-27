#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2Iop_queueCommand(M2C_UNK, s32, s32, M2C_UNK);

/* Tells the sound driver to end streaming after all of its voices have been given back. */
s32 Sg2StreamVoice_exit(void) {
    Sg2Iop_queueCommand(0x17, 0, 0, 0);
    return 0;
}
