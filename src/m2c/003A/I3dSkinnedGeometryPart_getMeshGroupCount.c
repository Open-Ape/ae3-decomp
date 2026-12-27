#include "common.h"
#include "m2c_macros.h"

/* Returns the number of mesh groups of a node of type 76 (a part of a skinned geometry); no caller. */
u32 I3dSkinnedGeometryPart_getMeshGroupCount(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 4) << 8) >> 8;
}
