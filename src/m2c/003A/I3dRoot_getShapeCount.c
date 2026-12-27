#include "common.h"
#include "m2c_macros.h"

/* Returns how many shapes a model has. */
u32 I3dRoot_getShapeCount(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x24) << 8) >> 8;
}
