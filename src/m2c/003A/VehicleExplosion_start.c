#include "common.h"
#include "m2c_macros.h"

/* Starts the explosions of a destroyed vehicle at a place, scattered within the given distances. */
void VehicleExplosion_start(void *arg0, s128 arg1, s128 arg2) {
    M2C_FIELD(arg0, s128 *, 0x10) = arg1;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
    M2C_FIELD(arg0, s128 *, 0x20) = arg2;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
}
