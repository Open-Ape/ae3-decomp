#include "common.h"



/* Data of node type 30: turns its first field from an address into an offset; called when a model is turned back to
 * file form, never in this game. */
void I3dNode_PointersToOffsets_type30(s32 *p) {
    if (*p != 0) {
        *p -= (s32)p;
    }
}
