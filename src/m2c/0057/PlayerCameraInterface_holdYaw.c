#include "common.h"
#include "m2c_macros.h"

M2C_UNK PlayerCameraBase_holdYaw(s32, s32);

/* Stops yaw interpolation and suspends automatic turning when requested, as when lying down, or releases the anchor. */
void PlayerCameraInterface_holdYaw(void *arg0, s32 arg1) {
    PlayerCameraBase_holdYaw(M2C_FIELD(arg0, s32 *, 8), arg1 & 0xFF);
}
