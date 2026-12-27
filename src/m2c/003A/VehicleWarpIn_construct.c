#include "common.h"
#include "m2c_macros.h"

/* Makes the effect with which a new vehicle appears, not started. */
void VehicleWarpIn_construct(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s8 *, 4) = 0;
}
