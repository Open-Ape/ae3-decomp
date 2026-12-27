#include "common.h"
#include "m2c_macros.h"

/* Returns the address behind the last of the blend weights of a node of type 89 (a shape hung on a model node). */
s32 I3dModelNodePart_getBlendWeightsEnd(void *arg0) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 8);
    return M2C_FIELD(temp_t6, s32 *, 8) + ((u32) (M2C_FIELD(temp_t6, s32 *, 4) << 8) >> 4);
}
