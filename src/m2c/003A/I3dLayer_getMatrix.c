#include "common.h"
#include "m2c_macros.h"

/* Returns one of the matrices of a node of type 38 (a texture layer of a material) by its number, unchecked; no caller. */
s32 I3dLayer_getMatrix(void *arg0, s32 arg1) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x38) + (arg1 * 0x10);
}
