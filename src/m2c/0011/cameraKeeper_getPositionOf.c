#include "common.h"
#include "m2c_macros.h"

/* Place of one of the cameras in the world. */
s128 cameraKeeper_getPositionOf(s32 arg0, s32 arg1) {
    return M2C_FIELD(((arg1 * 0x30) + arg0), s128 *, 0x10);
}
