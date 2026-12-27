#include "common.h"
#include "m2c_macros.h"

/* Returns the number of blend weights of a node of type 89 (a shape hung on a model node). */
u32 I3dModelNodePart_getBlendWeightCount(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 4) << 8) >> 8;
}
