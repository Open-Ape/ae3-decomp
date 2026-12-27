#include "common.h"
#include "m2c_macros.h"

/* Accepts a two-second firing burst with the first shot due immediately from the right gun. */
s32 PowerLoaderShoot_tryStart(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, f32 *, 8) = (f32) 2.0f;
    return 1;
}
