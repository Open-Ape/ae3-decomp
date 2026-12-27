#include "common.h"



/* Makes the addresses in the data of a record of type 86 (probably a mesh) relative to that data when a model file is
 * converted back; the game never does that. */
void I3dNode_PointersToOffsets_type86(s32 *p) {
    if (*p != 0) {
        *p -= (s32)p;
    }
}
