#include "common.h"
#include "m2c_macros.h"

/* Returns how many entries the list below the fourth child of a node of type 33 has. No caller in the game. */
u32 I3dNode_type33_getChild3ItemCount(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x34) << 8) >> 8;
}
