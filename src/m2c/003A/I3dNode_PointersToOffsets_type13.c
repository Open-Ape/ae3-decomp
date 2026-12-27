#include "common.h"



/* Node type 13: turns its first field from addresses into offsets for writing a model file, which the game never does. */
void I3dNode_PointersToOffsets_type13(s32 *p) {
    if (*p != 0) {
        *p -= (s32)p;
    }
}
