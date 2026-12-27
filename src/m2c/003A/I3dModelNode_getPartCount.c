#include "common.h"
#include "m2c_macros.h"

/* Returns how many parts a model node has; each part hangs a shape on it. */
u32 I3dModelNode_getPartCount(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x14) << 8) >> 8;
}
