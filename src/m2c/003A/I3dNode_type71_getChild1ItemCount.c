#include "common.h"
#include "m2c_macros.h"

/* Returns how many entries below the second child a record of type 71 (purpose open) has. */
u32 I3dNode_type71_getChild1ItemCount(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x14) << 8) >> 8;
}
