#include "common.h"
#include "m2c_macros.h"

/* Returns how many nodes the skeleton of a model file has. */
u32 I3dModelData_getNodeCount(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s32 *, 0x34) << 8) >> 8;
}
