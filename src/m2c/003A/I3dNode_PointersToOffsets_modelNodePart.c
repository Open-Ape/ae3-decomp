#include "common.h"



/* Node type 89 (a shape hung on a model node): turns its first field from addresses into offsets for writing a model
 * file, which the game never does. */
void I3dNode_PointersToOffsets_modelNodePart(s32 *p) {
    if (*p != 0) {
        *p -= (s32)p;
    }
}
