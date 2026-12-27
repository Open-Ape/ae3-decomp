#include "common.h"
#include "m2c_macros.h"

/* Whether the vehicle flashes at the moment. */
s32 VehicleFlash_isActive(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 4) != 0;
}
