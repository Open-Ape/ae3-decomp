#include "common.h"
#include "m2c_macros.h"

M2C_UNK **(***DebugMenuItems_get(s32, s32))(M2C_UNK);

/* Returns the length of a motion file, in the same unit of time that its keys use. */
f32 I3dMotionData_getLength(void *arg0) {
    return M2C_FIELD(arg0, f32 *, 0x18);
}
