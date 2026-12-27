#include "common.h"
#include "m2c_macros.h"

/* Returns the number of entries below the second child of a node of type 77 (a group of meshes); no caller. */
u32 I3dMeshGroup_getChild1ItemCount(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x14) << 8) >> 8;
}
