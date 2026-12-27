#include "common.h"
#include "m2c_macros.h"

/* Returns the entry with the given number from the list below the 16th child of a node of type 23, without a check of
 * the range. */
s32 I3dNode_type23_getItem(void *arg0, s32 arg1) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0xF8) + (arg1 * 0x10);
}
