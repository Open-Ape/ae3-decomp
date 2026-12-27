#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2Iop_queueCommand(M2C_UNK, s32, s32, M2C_UNK);

/* Tells the sound driver on the IOP to release one of the 48 voices when a stream is closed. */
s32 Sg2StreamVoice_close(s32 arg0) {
    Sg2Iop_queueCommand(0x19, arg0, 0, 0);
    return 0;
}
