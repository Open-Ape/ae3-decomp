#include "common.h"
#include "m2c_macros.h"

/* Returns the name text of one of the parts (each hangs a shape on it) of a model node by its number. */
s32 I3dModelNode_getPartName(void *arg0, s32 arg1) {
    return M2C_FIELD(((arg1 * 0x10) + M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x18)), s32 *, 0xC);
}
