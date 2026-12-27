#include "common.h"
#include "m2c_macros.h"

/* Returns how many entries the list below the second child of a node of type 31 has; no caller in the game. */
u32 I3dNode_type31_getItemCount(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x14) << 8) >> 8;
}
