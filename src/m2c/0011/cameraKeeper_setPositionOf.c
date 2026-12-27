#include "common.h"
#include "m2c_macros.h"

/* Sets the place of one of the cameras; the short form without a number does this for the selected one. */
void cameraKeeper_setPositionOf(s32 arg0, s128 arg1, s32 arg2) {
    M2C_FIELD(((arg2 * 0x30) + arg0), s128 *, 0x10) = arg1;
}
