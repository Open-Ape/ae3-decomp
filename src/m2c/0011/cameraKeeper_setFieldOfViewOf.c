#include "common.h"
#include "m2c_macros.h"

/* Sets the field of view of one of the cameras in degrees. */
void cameraKeeper_setFieldOfViewOf(s32 arg0, s32 arg1, f32 fparg0) {
    M2C_FIELD(((arg1 * 0x30) + arg0), f32 *, 0x30) = fparg0;
}
