#include "common.h"
#include "m2c_macros.h"

/* Returns the 16-byte record of one of the texture layers of a material by its number; the number is not checked. */
s32 I3dMaterial_getLayer(void *arg0, s32 arg1) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 8) + (arg1 * 0x10);
}
