#include "common.h"
#include "m2c_macros.h"

/* Returns how many groups of triangle strips a record of type 86 (probably a mesh) has. */
u32 I3dNode_type86_getStripGroupCount(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 4) << 8) >> 8;
}
