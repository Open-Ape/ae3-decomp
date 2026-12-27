#include "common.h"
#include "m2c_macros.h"

/* Returns the address behind the last entry of the list below the second child of a node of type 31, where a loop over
 * it ends; no caller. */
s32 I3dNode_type31_getItemsEnd(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 8) + 0x10;
    return M2C_FIELD(temp_t7, s32 *, 8) + ((u32) (M2C_FIELD(temp_t7, s32 *, 4) << 8) >> 4);
}
