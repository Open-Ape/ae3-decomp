/* matching device: folder options -O2 -G0 -fno-gcse */
#include "common.h"
#include "m2c_macros.h"

/* Node type 77 (a group of meshes with one material): turns two fields, a table and its entries from addresses into
 * offsets to write a model file; never done. */
void I3dNode_PointersToOffsets_meshGroup(u32 p)
{
    u32 i;
    u32 count;
    count = M2C_FIELD(p, u8 *, 14);
    for (i = 0; i < count; i++) {
        u32 *slot = (u32 *)(M2C_FIELD(p, s32 *, 4) + (i << 2));
        if (*slot)
            *slot -= (u32)p;
    }
    if (M2C_FIELD(p, u32 *, 0))
        M2C_FIELD(p, u32 *, 0) -= (u32)p;
    if (M2C_FIELD(p, s32 *, 4))
        M2C_FIELD(p, s32 *, 4) -= (u32)p;
    if (M2C_FIELD(p, u32 *, 8))
        M2C_FIELD(p, u32 *, 8) -= (u32)p;
}
