#include "common.h"
#include "m2c_macros.h"

/* Sets start and end point of the laser line and its two colours; only the first colour is used for drawing. */
void LaserSight_setEndsAndColors(void *arg0, s128 arg1, s128 arg2, s32 arg3, s32 arg4) {
    M2C_FIELD(arg0, s128 *, 0) = arg1;
    M2C_FIELD(arg0, s128 *, 0x10) = arg2;
    M2C_FIELD(arg0, s32 *, 0x30) = arg3;
    M2C_FIELD(arg0, s32 *, 0x34) = arg4;
}
