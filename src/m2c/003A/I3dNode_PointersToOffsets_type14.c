#include "common.h"
/* Node type 14: turns its second field from addresses into offsets for writing a model file, which the game never does. */
void I3dNode_PointersToOffsets_type14(s32 *p) { if (p[1] != 0) p[1] -= (s32)p; }
