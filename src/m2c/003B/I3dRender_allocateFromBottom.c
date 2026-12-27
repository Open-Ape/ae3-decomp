#include "common.h"
#include "m2c_macros.h"

/* Takes a block (size in units of 16 bytes) from the lower end of the packet memory, where the packets grow. No caller
 * in the game. */
s32 I3dRender_allocateFromBottom(void *arg0, s32 arg1) {
    s32 r = M2C_FIELD(arg0, s32 *, 0x14);
    M2C_FIELD(arg0, s32 *, 0x14) = (r + arg1 * 0x10 + 0xF) & ~0xF;
    return r;
}
