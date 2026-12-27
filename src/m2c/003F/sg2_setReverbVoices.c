#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2Iop_queueCommand(M2C_UNK, M2C_UNK, s32, s32);

/* Sends which of the 24 voices of each core go through the reverb; nothing in the game calls this one. */
void sg2_setReverbVoices(s32 arg0, s32 arg1) {
    Sg2Iop_queueCommand(9, 0, arg0, arg1);
}
