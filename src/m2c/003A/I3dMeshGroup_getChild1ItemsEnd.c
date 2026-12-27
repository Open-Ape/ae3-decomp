#include "common.h"
#include "m2c_macros.h"

/* Returns the address behind the last of the entries below the second child of a node of type 77 (a group of meshes);
 * no caller. */
s32 I3dMeshGroup_getChild1ItemsEnd(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 8) + 0x10;
    return M2C_FIELD(temp_t7, s32 *, 8) + ((u32) (M2C_FIELD(temp_t7, s32 *, 4) << 8) >> 4);
}
