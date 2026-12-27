#include "common.h"
#include "m2c_macros.h"

/* Returns the address behind the last record of the parts (each hangs a shape on it) of a model node, where a loop
 * over them stops. */
s32 I3dModelNode_getPartsEnd(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 8) + 0x10;
    return M2C_FIELD(temp_t7, s32 *, 8) + ((u32) (M2C_FIELD(temp_t7, s32 *, 4) << 8) >> 4);
}
