#include "common.h"

/* Makes the addresses in the data of a record of type 52 (purpose open) relative to that data when a model file is
 * converted back; the game never does that. */
void I3dNode_PointersToOffsets_type52(u32 *p)
{
    if (p[8])
        p[8] -= (u32)p;
    if (p[9])
        p[9] -= (u32)p;
    if (p[10])
        p[10] -= (u32)p;
}
