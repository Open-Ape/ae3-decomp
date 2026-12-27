#include "common.h"
#include "m2c_macros.h"

/* Returns the number of entries below the first child of a node of type 85; no caller. */
u32 I3dNode_type85_getItemCount(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 4) << 8) >> 8;
}
