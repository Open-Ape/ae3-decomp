#include "common.h"
#include "m2c_macros.h"

/* Returns the number of matrices of a node of type 38 (a texture layer of a material); no caller. */
u32 I3dLayer_getMatrixCount(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x34) << 8) >> 8;
}
