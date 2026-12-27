#include "common.h"
#include "m2c_macros.h"

s32 I3dNode_findByName(void *, const char *);

/* Tells whether a model node has a part with this name. */
s32 I3dModelNode_hasPart(void *arg0, const char *arg1) {
    return ~I3dNode_findByName(M2C_FIELD(arg0, s32 *, 8) + 0x10, arg1) != 0;
}
