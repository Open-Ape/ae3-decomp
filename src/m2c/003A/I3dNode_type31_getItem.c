#include "common.h"
#include "m2c_macros.h"

/* Returns the entry with the given number from the list below the second child of a node of type 31, without a check
 * of the range. */
s32 I3dNode_type31_getItem(void *arg0, s32 arg1) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x18) + (arg1 * 0x10);
}
