#include "common.h"
#include "m2c_macros.h"

/* Returns the name of one of the vertex position streams of a node of type 86 (probably a mesh) by its number; no
 * caller. */
s32 I3dNode_type86_getPointStreamName(void *arg0, s32 arg1) {
    return M2C_FIELD(((arg1 * 0x10) + M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x48)), s32 *, 0xC);
}
