#include "common.h"
#include "m2c_macros.h"

void cameraKeeper_setTargetOf(void *, s128, s32);

/* Sets the point at which the current camera looks. */
void cameraKeeper_setTarget(void *arg0, s128 arg1) {
    cameraKeeper_setTargetOf(arg0, arg1, M2C_FIELD(arg0, s32 *, 0x40));
}
