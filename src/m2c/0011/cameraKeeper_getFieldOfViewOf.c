#include "common.h"
#include "m2c_macros.h"

/* Field of view of one of the cameras in degrees. */
f32 cameraKeeper_getFieldOfViewOf(s32 arg0, s32 arg1) {
    return M2C_FIELD(((arg1 * 0x30) + arg0), f32 *, 0x30);
}
