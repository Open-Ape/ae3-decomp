#include "common.h"
#include "m2c_macros.h"

/* Returns one of the entries below the second child of a node of type 77 (a group of meshes) by its number, unchecked;
 * no caller. */
s32 I3dMeshGroup_getChild1Item(void *arg0, s32 arg1) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x18) + (arg1 * 0x10);
}
