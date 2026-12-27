#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2Iop_queueSlowCommand(M2C_UNK, s32, s32, s32);

/* Requests a copy from sound memory to IOP memory (size in bytes) and returns a number to check its state with. */
s32 sg2_transferSpuToIop(s32 arg0, s32 arg1, s32 arg2) {
    return Sg2Iop_queueSlowCommand(0x14, arg0, arg1, arg2);
}
