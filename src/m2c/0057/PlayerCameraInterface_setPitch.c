#include "common.h"
#include "m2c_macros.h"

M2C_UNK PlayerCamera_setPitch(void *, f32);

/* Sets the camera pitch immediately in radians, for example to frame the stage-clear pose. */
void PlayerCameraInterface_setPitch(void *arg0, f32 argf0) {
    PlayerCamera_setPitch(M2C_FIELD(arg0, s32 *, 8), argf0);
}
