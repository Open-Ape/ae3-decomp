#include "common.h"
#include "m2c_macros.h"

/* Data of node type 56: turns two tables and all their entries from offsets into addresses; called when a model file
 * is made ready after loading. */
void I3dNode_OffsetsToPointers_type56(u32 p)
{
    u32 i;
    u32 count;

    if (M2C_FIELD(p, u32 *, 0))
        M2C_FIELD(p, u32 *, 0) += (u32)p;
    if (M2C_FIELD(p, u32 *, 4))
        M2C_FIELD(p, u32 *, 4) += (u32)p;
    count = M2C_FIELD(p, u32 *, 8);
    for (i = 0; i < count; i++) {
        {
            u32 *slot = (u32 *)(M2C_FIELD(p, u32 *, 4) + (i << 2));
            if (*slot)
                *slot += (u32)p;
        }
        {
            u32 *slot = (u32 *)(M2C_FIELD(p, u32 *, 0) + (i << 2));
            if (*slot)
                *slot += (u32)p;
        }
    }
}
