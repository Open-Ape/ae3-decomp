#include "common.h"
#include "m2c_macros.h"

/* Sets the function, and its argument, that closes the packet chain of each frame; without it a plain end tag is
 * written. No caller in the game. */
s32 I3dRender_setEndFunction(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0x70A8) = arg1;
    M2C_FIELD(arg0, s32 *, 0x70AC) = arg2;
    return 0;
}
