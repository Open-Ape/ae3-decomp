#include "common.h"
#include "m2c_macros.h"

/* Point at which one of the cameras looks. */
s128 cameraKeeper_getTargetOf(s32 arg0, s32 arg1) {
    return M2C_FIELD(((arg1 * 0x30) + arg0), s128 *, 0x20);
}
