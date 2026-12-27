#include "common.h"



/* Node type 76 (a part of a skinned geometry): turns its first field from addresses into offsets for writing a model
 * file, which the game never does. */
void I3dNode_PointersToOffsets_skinnedGeometryPart(s32 *p) {
    if (*p != 0) {
        *p -= (s32)p;
    }
}
