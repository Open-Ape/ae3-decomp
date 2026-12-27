#include "common.h"

/* Node type 14: turns its second field from offsets into addresses when a model file is loaded. */
void I3dNode_OffsetsToPointers_type14(u32 *p)
{
    if (p[1])
        p[1] += (u32)p;
}
