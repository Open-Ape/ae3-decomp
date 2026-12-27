#include "common.h"
#include "m2c_macros.h"

M2C_UNK cameraKeeper_setFieldOfViewOf(s32, s32, f32);

/* Sets the field of view of the current camera in degrees; smaller values enlarge the picture. */
void cameraKeeper_setFieldOfView(void *arg0, f32 argf0) {
    cameraKeeper_setFieldOfViewOf(arg0, M2C_FIELD(arg0, s32 *, 0x40), argf0);
}
