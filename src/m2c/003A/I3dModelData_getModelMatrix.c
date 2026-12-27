#include "common.h"
#include "m2c_macros.h"

/* Returns the matrix of a node relative to the model, as the model was built. */
s32 I3dModelData_getModelMatrix(void *arg0, s32 arg1) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s32 *, 0x14) + (arg1 << 6);
}
