#include "common.h"
#include "m2c_macros.h"

f32 cameraKeeper_getFieldOfViewOf(void *, s32);

/* Field of view of the current camera in degrees. */
f32 cameraKeeper_getFieldOfView(void *arg0) {
    return cameraKeeper_getFieldOfViewOf(arg0, M2C_FIELD(arg0, s32 *, 0x40));
}
