#include "common.h"
#include "m2c_macros.h"

/* Returns the address behind the last of the meshes of a node of type 77 (a group of meshes), where the drawing loops
 * end. */
s32 I3dMeshGroup_getMeshesEnd(void *arg0) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 8);
    return M2C_FIELD(temp_t6, s32 *, 8) + ((u32) (M2C_FIELD(temp_t6, s32 *, 4) << 8) >> 4);
}
