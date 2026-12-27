#include "common.h"
#include "m2c_macros.h"

s32 I3dNode_findByName(void *, const char *);

/* Returns the entry with the given name below the fourth child of a node of type 33; the name has to exist, a failed
 * search is not noticed. */
s32 I3dNode_type33_findChild3Item(void *arg0, const char *arg1) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 8) + 0x30;
    return M2C_FIELD(temp_s0, s32 *, 8) + (I3dNode_findByName(temp_s0, arg1) * 0x10);
}
