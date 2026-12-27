#include "common.h"
#include "m2c_macros.h"

/* Returns the address behind the last of the matrices of a node of type 38 (a texture layer of a material); no caller. */
s32 I3dLayer_getMatricesEnd(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 8) + 0x30;
    return M2C_FIELD(temp_t7, s32 *, 8) + ((u32) (M2C_FIELD(temp_t7, s32 *, 4) << 8) >> 4);
}
