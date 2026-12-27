#include "common.h"
#include "m2c_macros.h"

/* Sets start and end point of the laser line. */
void LaserSight_setEnds(void *arg0, s128 arg1, s128 arg2) {
    M2C_FIELD(arg0, s128 *, 0) = arg1;
    M2C_FIELD(arg0, s128 *, 0x10) = arg2;
}
