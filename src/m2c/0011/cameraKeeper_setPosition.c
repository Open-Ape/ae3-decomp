#include "common.h"
#include "m2c_macros.h"

void cameraKeeper_setPositionOf(void *, s128, s32);

/* Moves the current camera to a place in the world; the film screens do this for their camera movements. */
void cameraKeeper_setPosition(void *arg0, s128 arg1) {
    cameraKeeper_setPositionOf(arg0, arg1, M2C_FIELD(arg0, s32 *, 0x40));
}
