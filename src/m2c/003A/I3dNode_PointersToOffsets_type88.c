#include "common.h"

/* Node type 88 (probably a curve of single numbers): turns three fields from byte 8 on from addresses into offsets for
 * writing a model file, which the game never does. */
void I3dNode_PointersToOffsets_type88(u32 *p)
{
    if (p[2])
        p[2] -= (u32)p;
    if (p[3])
        p[3] -= (u32)p;
    if (p[4])
        p[4] -= (u32)p;
}
