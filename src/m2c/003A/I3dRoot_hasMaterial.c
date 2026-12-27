#include "common.h"
#include "m2c_macros.h"

s32 I3dNode_findByName(void *, const char *);

/* Tells whether a model has a material with this name. */
s32 I3dRoot_hasMaterial(void *arg0, const char *arg1) {
    return ~I3dNode_findByName(M2C_FIELD(arg0, void **, 8), arg1) != 0;
}
