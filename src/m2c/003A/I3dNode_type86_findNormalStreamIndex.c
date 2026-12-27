#include "common.h"
#include "m2c_macros.h"

s32 I3dNode_findByName(void *, const char *);

/* Searches the sorted normal streams of a node of type 86 (probably a mesh) for a name; returns the number, or -1; no
 * caller. */
s32 I3dNode_type86_findNormalStreamIndex(void *arg0, const char *arg1) {
    return I3dNode_findByName(M2C_FIELD(arg0, s32 *, 8) + 0x20, arg1);
}
