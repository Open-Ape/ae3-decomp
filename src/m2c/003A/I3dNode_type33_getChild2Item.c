#include "common.h"
#include "m2c_macros.h"

/* Returns the entry with the given number from the list below the third child of a node of type 33, without a range
 * check. No caller in the game. */
s32 I3dNode_type33_getChild2Item(void *arg0, s32 arg1) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x28) + (arg1 * 0x10);
}
