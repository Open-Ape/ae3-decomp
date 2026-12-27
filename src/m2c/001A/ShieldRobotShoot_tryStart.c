#include "common.h"
#include "m2c_macros.h"

/* Accepts a three-second firing burst with the first shot due immediately from the right gun. */
s32 ShieldRobotShoot_tryStart(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, f32 *, 8) = (f32) 3.0f;
    return 1;
}
