#include "common.h"
#include "m2c_macros.h"

s32 I3dNode_findByName(void *, const char *);

/* Searches the entries below the second child of a record of type 86 (probably a mesh) by name and returns the number,
 * or -1. */
s32 I3dNode_type86_findChild1ItemIndex(void *arg0, const char *arg1) {
    return I3dNode_findByName(M2C_FIELD(arg0, s32 *, 8) + 0x10, arg1);
}
