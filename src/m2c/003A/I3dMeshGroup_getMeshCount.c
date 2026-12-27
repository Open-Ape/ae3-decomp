#include "common.h"
#include "m2c_macros.h"

/* Returns the number of meshes of a node of type 77 (a group of meshes); no caller. */
u32 I3dMeshGroup_getMeshCount(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 4) << 8) >> 8;
}
