#include "common.h"
#include "m2c_macros.h"

s32 I3dNode_findByName(void *, const char *);

/* Returns the record of the material with this name in a model; a missing name is not caught. */
s32 I3dRoot_findMaterial(void *arg0, const char *arg1) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 8);
    return M2C_FIELD(temp_s0, s32 *, 8) + (I3dNode_findByName(temp_s0, arg1) * 0x10);
}
