#include "common.h"
#include "m2c_macros.h"

/* Returns the address behind the last of the parts of a node of type 69 (rigid geometry); no caller. */
s32 I3dRigidGeometry_getPartsEnd(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 8) + 0x10;
    return M2C_FIELD(temp_t7, s32 *, 8) + ((u32) (M2C_FIELD(temp_t7, s32 *, 4) << 8) >> 4);
}
