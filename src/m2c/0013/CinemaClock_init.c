#include "common.h"
#include "m2c_macros.h"

/* Sets the film clock to the start and the length of a film to 15 seconds or 900 frames. */
void CinemaClock_init(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, f32 *, 8) = 15.0f;
    M2C_FIELD(arg0, s32 *, 0xC) = 0x384;
    M2C_FIELD(arg0, s32 *, 0) = 0;
#ifndef VERSION_SCPS_15096
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
#endif
}
