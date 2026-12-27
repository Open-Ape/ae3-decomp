#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2Iop_queueSlowCommand(M2C_UNK, s32, s32, s32);

/* Second copy of the function that requests a transfer from IOP memory to sound memory, used by the double-buffered
 * loader. */
s32 sg2_transferIopToSpuTwin(s32 arg0, s32 arg1, s32 arg2) {
    return Sg2Iop_queueSlowCommand(0x13, arg0, arg1, arg2);
}
