#include "common.h"
#include "m2c_macros.h"

/* Makes the effect of an appearing vehicle, not started; copy for derived classes, which nothing calls. */
void VehicleWarpIn_construct_base(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s8 *, 4) = 0;
}
