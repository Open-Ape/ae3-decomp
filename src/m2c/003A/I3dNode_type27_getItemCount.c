#include "common.h"
#include "m2c_macros.h"

/* Returns how many entries the list below the first child of a node of type 27 has; no caller in the game. */
u32 I3dNode_type27_getItemCount(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 4) << 8) >> 8;
}
