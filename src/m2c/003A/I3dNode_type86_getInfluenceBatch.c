#include "common.h"
#include "m2c_macros.h"

/* Returns one of the influence batches (one bone each) of a node of type 86 (probably a mesh) by its number,
 * unchecked; no caller. */
s32 I3dNode_type86_getInfluenceBatch(void *arg0, s32 arg1) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x58) + (arg1 * 0x10);
}
