#include "common.h"

/* Node type 38 (a texture layer of a material): turns the fields at bytes 20 and 24 from addresses into offsets to
 * write a model file; never done. */
void I3dNode_PointersToOffsets_layer(u32 *p)
{
    if (p[5])
        p[5] -= (u32)p;
    if (p[6])
        p[6] -= (u32)p;
}
