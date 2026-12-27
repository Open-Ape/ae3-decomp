#include "common.h"
#include "m2c_macros.h"

s32 I3dNode_findByName(void *, const char *);

/* Returns the number of the part with this name in a model node, or -1 if there is none. */
s32 I3dModelNode_findPartIndex(void *arg0, const char *arg1) {
    return I3dNode_findByName(M2C_FIELD(arg0, s32 *, 8) + 0x10, arg1);
}
