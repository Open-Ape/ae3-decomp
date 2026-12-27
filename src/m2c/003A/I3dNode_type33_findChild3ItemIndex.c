#include "common.h"
#include "m2c_macros.h"

s32 I3dNode_findByName(void *, const char *);

/* Searches the sorted list below the fourth child of a node of type 33 for a name; gives its number or -1. No caller
 * in the game. */
s32 I3dNode_type33_findChild3ItemIndex(void *arg0, const char *arg1) {
    return I3dNode_findByName(M2C_FIELD(arg0, s32 *, 8) + 0x30, arg1);
}
