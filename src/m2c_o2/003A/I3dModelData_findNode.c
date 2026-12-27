#include "common.h"
#include "m2c_macros.h"

s32 i3d_findName(s32 *, u32, s32);

/* Returns the number of the node with this name, or -1; collision data uses it to find the bones of its parts. */
s32 I3dModelData_findNode(void *self, s32 name)
{
    void *p = M2C_FIELD(self, void **, 0x10);
    s32 index = i3d_findName(M2C_FIELD(p, s32 **, 0x20), M2C_FIELD(p, u16 *, 0x2E), name);
    s32 result = -1;
    if (index >= 0)
        result = M2C_FIELD(p, u16 **, 0x1C)[index];
    return result;
}
