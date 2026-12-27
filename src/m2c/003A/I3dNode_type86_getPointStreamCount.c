#include "common.h"
#include "m2c_macros.h"

/* Returns the number of vertex position streams of a node of type 86 (probably a mesh); no caller. */
u32 I3dNode_type86_getPointStreamCount(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x44) << 8) >> 8;
}
