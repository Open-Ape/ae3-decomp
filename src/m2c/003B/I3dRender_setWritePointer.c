#include "common.h"
#include "m2c_macros.h"

/* Sets the place in the packet memory where the next packet is written; called after each packet with its end. */
s32 I3dRender_setWritePointer(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x14) = arg1;
    return 0;
}
