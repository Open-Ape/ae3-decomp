#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2Iop_queueCommand(M2C_UNK, s32, s32, M2C_UNK);

/* Tells the sound driver to prepare streaming; called when the sound stream system starts. */
s32 Sg2StreamVoice_init(void) {
    Sg2Iop_queueCommand(0x16, 0, 0, 0);
    return 0;
}
