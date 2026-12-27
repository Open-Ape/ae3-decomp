#include "common.h"
#include "m2c_macros.h"

/* Returns the address behind the last of the groups of triangle strips of a record of type 86 (probably a mesh), where
 * a loop over them stops. */
s32 I3dNode_type86_getStripGroupsEnd(void *arg0) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 8);
    return M2C_FIELD(temp_t6, s32 *, 8) + ((u32) (M2C_FIELD(temp_t6, s32 *, 4) << 8) >> 4);
}
