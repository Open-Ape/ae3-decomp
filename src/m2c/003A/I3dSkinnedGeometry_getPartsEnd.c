#include "common.h"
#include "m2c_macros.h"

/* Returns the address behind the last of the parts of a node of type 70 (skinned geometry); no caller. */
s32 I3dSkinnedGeometry_getPartsEnd(void *arg0) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 8);
    return M2C_FIELD(temp_t6, s32 *, 8) + ((u32) (M2C_FIELD(temp_t6, s32 *, 4) << 8) >> 4);
}
