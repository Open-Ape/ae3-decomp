#include "common.h"
#include "m2c_macros.h"

/* Makes the explosion of a vehicle, not started and with size 1. */
void VehicleExplosion_construct(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, f32 *, 8) = 1.0f;
}
