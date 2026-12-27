#include "common.h"
#include "m2c_macros.h"

/* Starts the effect with which a new vehicle appears, at the given place. */
void VehicleWarpIn_start(void *arg0, s128 arg1) {
    M2C_FIELD(arg0, s128 *, 0x10) = arg1;
    M2C_FIELD(arg0, s8 *, 4) = 1;
}
