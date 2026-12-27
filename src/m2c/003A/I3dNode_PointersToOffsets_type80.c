#include "common.h"

/* Makes the addresses in the data of a record of type 80 (purpose open) relative to that data when a model file is
 * converted back; the game never does that. */
void I3dNode_PointersToOffsets_type80(u32 *p)
{
    if (p[2])
        p[2] -= (u32)p;
    if (p[4])
        p[4] -= (u32)p;
    if (p[6])
        p[6] -= (u32)p;
}
