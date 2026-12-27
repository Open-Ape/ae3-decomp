#include "common.h"
#include "m2c_macros.h"

/* Stores the field of view of the film camera, in degrees, for one frame of a track; this is the zoom of the player. */
void cameraKeeper_recordFieldOfView(s32 arg0, s32 arg1, s32 arg2, f32 fparg0) {
    M2C_FIELD(((arg2 * 0x18) + M2C_FIELD(((arg1 * 4) + arg0), s32 *, 0x44)), f32 *, 0x14) = fparg0;
}
