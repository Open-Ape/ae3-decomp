#include "common.h"
#include "m2c_macros.h"

M2C_UNK PlayerCamera_reset(s32, s32);

/* Puts the camera at once behind its target, on request with the built-in normal settings. */
void PlayerCameraInterface_reset(void *arg0, s32 arg1) {
    PlayerCamera_reset(M2C_FIELD(arg0, s32 *, 8), arg1 & 0xFF);
}
