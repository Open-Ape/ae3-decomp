#include "common.h"
#include "m2c_macros.h"

/* Returns the address behind the last of the influence batches (one bone each) of a node of type 86 (probably a mesh);
 * no caller. */
s32 I3dNode_type86_getInfluenceBatchesEnd(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 8) + 0x50;
    return M2C_FIELD(temp_t7, s32 *, 8) + ((u32) (M2C_FIELD(temp_t7, s32 *, 4) << 8) >> 4);
}
