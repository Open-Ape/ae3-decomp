#include "common.h"
#include "m2c_macros.h"

/* Returns one of the entries below the first child of a node of type 11 by its number, unchecked; no caller. */
s32 I3dNode_type11_getItem(void *arg0, s32 arg1) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 8) + (arg1 * 0x10);
}
