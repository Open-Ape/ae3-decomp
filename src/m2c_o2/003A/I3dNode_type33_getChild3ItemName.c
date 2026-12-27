#include "common.h"
#include "m2c_macros.h"

/* Returns the name of the entry with the given number in the list below the fourth child of a node of type 33. No
 * caller in the game. */
s32 I3dNode_type33_getChild3ItemName(void *arg0, s32 arg1) {
    return M2C_FIELD(((arg1 * 0x10) + M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x38)), s32 *, 0xC);
}
