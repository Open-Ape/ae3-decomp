#include "common.h"

/* Turns the offsets in the data of a record of type 52 (purpose open) into addresses when a model file has been loaded. */
void I3dNode_OffsetsToPointers_type52(u32 *p)
{
    if (p[8])
        p[8] += (u32)p;
    if (p[9])
        p[9] += (u32)p;
    if (p[10])
        p[10] += (u32)p;
}
