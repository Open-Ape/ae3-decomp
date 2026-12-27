#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2Iop_queueSlowCommand(M2C_UNK, s32, s32, s32);

/* Requests a copy from IOP memory to sound memory (size in bytes) and returns a number for sg2_getTransferState to
 * check it with. */
s32 sg2_transferIopToSpu(s32 arg0, s32 arg1, s32 arg2) {
    return Sg2Iop_queueSlowCommand(0x13, arg0, arg1, arg2);
}
