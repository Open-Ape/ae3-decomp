#include "common.h"
#include "m2c_macros.h"

M2C_UNK PlayerCamera_setYawFromTarget(void *, f32);

/* Sets yaw relative to the target's adjusted heading in radians, for example to face the player during the stage-clear
 * pose. */
void PlayerCameraInterface_setYawFromTarget(void *arg0, f32 argf0) {
    PlayerCamera_setYawFromTarget(M2C_FIELD(arg0, s32 *, 8), argf0);
}
