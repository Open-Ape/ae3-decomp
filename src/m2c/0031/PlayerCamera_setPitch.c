#include "common.h"
#include "m2c_macros.h"

s32 (***Camera_getActiveRequest(s64))(M2C_UNK);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Sets the vertical angle of the camera at once, in radians, if it has a target. */
void PlayerCamera_setPitch(void *arg0, f32 fparg0) {
    if (M2C_FIELD(arg0, s32 *, 0x8C) != 0) {
        M2C_FIELD(arg0, s32 *, 0x23C) = 0;
        M2C_FIELD(arg0, f32 *, 0x24C) = fparg0;
        M2C_FIELD(arg0, f32 *, 0x254) = fparg0;
        M2C_FIELD(arg0, s32 *, 0x240) = 0;
        M2C_FIELD(arg0, f32 *, 0x250) = fparg0;
    }
}
