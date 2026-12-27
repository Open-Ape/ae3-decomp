#include "common.h"
#include "m2c_macros.h"

s32 I3dNode_findByName(void *, const char *);

/* Tells whether the sorted list below the second child of a node of type 31 has an entry with the given name; no
 * caller in the game. */
s32 I3dNode_type31_hasItem(void *arg0, const char *arg1) {
    return ~I3dNode_findByName(M2C_FIELD(arg0, s32 *, 8) + 0x10, arg1) != 0;
}
