#include "common.h"
#include "m2c_macros.h"

/* Returns the number of normal streams of a node of type 86 (probably a mesh); no caller. */
u32 I3dNode_type86_getNormalStreamCount(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x24) << 8) >> 8;
}
