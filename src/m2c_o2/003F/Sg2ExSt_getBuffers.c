#include "common.h"
#include "m2c_macros.h"

/* Gives address and size of the buffers of a stream in IOP memory and in sound memory; nothing in the game calls it. */
s32 Sg2ExSt_getBuffers(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4) {
    *arg1 = M2C_FIELD(arg0, s32 *, 0x230);
    *arg2 = M2C_FIELD(arg0, s32 *, 0x234);
    *arg3 = M2C_FIELD(arg0, s32 *, 0x238);
    *arg4 = M2C_FIELD(arg0, s32 *, 0x23C);
    return 0;
}
