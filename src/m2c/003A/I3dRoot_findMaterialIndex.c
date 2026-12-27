#include "common.h"
#include "m2c_macros.h"

s32 I3dNode_findByName(void *, const char *);

/* Searches the materials of a model by name; the number found, or -1, is left as the result. */
void I3dRoot_findMaterialIndex(void *arg0, const char *arg1) {
    I3dNode_findByName(M2C_FIELD(arg0, void **, 8), arg1);
}
