#include "common.h"
#include "m2c_macros.h"

/* Returns how many texture layers a material has. */
u32 I3dMaterial_getLayerCount(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 4) << 8) >> 8;
}
