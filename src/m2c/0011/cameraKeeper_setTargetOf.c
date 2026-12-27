#include "common.h"
#include "m2c_macros.h"

/* Sets the point at which one of the cameras looks. */
void cameraKeeper_setTargetOf(s32 arg0, s128 arg1, s32 arg2) {
    M2C_FIELD(((arg2 * 0x30) + arg0), s128 *, 0x20) = arg1;
}
