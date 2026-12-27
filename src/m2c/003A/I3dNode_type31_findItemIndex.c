#include "common.h"
#include "m2c_macros.h"

s32 I3dNode_findByName(void *, const char *);

/* Returns the number of the entry with the given name below the second child of a node of type 31, or -1; no caller in
 * the game. */
s32 I3dNode_type31_findItemIndex(void *arg0, const char *arg1) {
    return I3dNode_findByName(M2C_FIELD(arg0, s32 *, 8) + 0x10, arg1);
}
