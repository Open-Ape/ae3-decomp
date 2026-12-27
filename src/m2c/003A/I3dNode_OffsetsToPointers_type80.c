#include "common.h"

/* Turns the offsets in the data of a record of type 80 (purpose open) into addresses when a model file has been loaded. */
void I3dNode_OffsetsToPointers_type80(u32 *p)
{
    if (p[2])
        p[2] += (u32)p;
    if (p[4])
        p[4] += (u32)p;
    if (p[6])
        p[6] += (u32)p;
}
