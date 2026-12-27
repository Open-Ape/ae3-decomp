#include "common.h"
#include "m2c_macros.h"

/* Returns one text of the separate name list in the root data of a model by its index. */
s32 I3dModelData_getName(void *arg0, s32 arg1) {
    return M2C_FIELD(((arg1 * 0x4) + M2C_FIELD(M2C_FIELD(arg0, void **, 16), s32 *, 0x18)), s32 *, 0x0);
}
