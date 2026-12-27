#include "common.h"
#include "m2c_macros.h"

s32 I3dNode_findByName(void *, const char *);

/* Tells whether the list below the fourth child of a node of type 33 has an entry with this name. No caller in the game. */
s32 I3dNode_type33_hasChild3Item(void *arg0, const char *arg1) {
    return ~I3dNode_findByName(M2C_FIELD(arg0, s32 *, 8) + 0x30, arg1) != 0;
}
