#include "common.h"
#include "m2c_macros.h"

/* Returns the matrix of a node relative to its parent, as the model was built. */
s32 I3dModelData_getLocalMatrix(void *arg0, s32 arg1) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s32 *, 0x10) + (arg1 << 6);
}
