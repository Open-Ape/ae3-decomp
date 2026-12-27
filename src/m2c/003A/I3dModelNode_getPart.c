#include "common.h"
#include "m2c_macros.h"

/* Returns the 16-byte record of one of the parts (each hangs a shape on it) of a model node by its number; the number
 * is not checked. */
s32 I3dModelNode_getPart(void *arg0, s32 arg1) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x18) + (arg1 * 0x10);
}
