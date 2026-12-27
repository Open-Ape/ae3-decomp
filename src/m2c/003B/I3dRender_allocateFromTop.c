#include "common.h"
#include "m2c_macros.h"

/* Takes a block (size in units of 16 bytes) from the upper end of the packet memory; it is valid for this frame and
 * never given back. */
s32 I3dRender_allocateFromTop(void *arg0, s32 arg1) {
    return M2C_FIELD(arg0, s32 *, 0x18) = (s32) ((M2C_FIELD(arg0, s32 *, 0x18) - (arg1 * 0x10)) & ~0xF);
}
