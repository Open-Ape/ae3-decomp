#include "common.h"
#include "m2c_macros.h"

/* Tells whether a motion file has the only version that this library reads, 0x20001. */
s32 I3dMotionData_isVersionSupported(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 8) == 0x20001;
}
