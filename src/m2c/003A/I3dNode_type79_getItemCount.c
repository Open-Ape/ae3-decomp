#include "common.h"
#include "m2c_macros.h"

/* Returns how many entries below the first child a record of type 79 (purpose open) has. */
u32 I3dNode_type79_getItemCount(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 4) << 8) >> 8;
}
