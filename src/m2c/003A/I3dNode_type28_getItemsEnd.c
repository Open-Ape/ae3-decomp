#include "common.h"
#include "m2c_macros.h"

/* Returns the address behind the last entry of the list below the first child of a node of type 28, where a loop over
 * it ends; no caller. */
s32 I3dNode_type28_getItemsEnd(void *arg0) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 8);
    return M2C_FIELD(temp_t6, s32 *, 8) + ((u32) (M2C_FIELD(temp_t6, s32 *, 4) << 8) >> 4);
}
