#include "common.h"
#include "m2c_macros.h"

s32 I3dNode_findByName(void *, const char *);

/* Searches the entries below the second child of a record of type 86 (probably a mesh) by name and returns the 16-byte
 * record found; a missing name is not caught. */
s32 I3dNode_type86_findChild1Item(void *arg0, const char *arg1) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 8) + 0x10;
    return M2C_FIELD(temp_s0, s32 *, 8) + (I3dNode_findByName(temp_s0, arg1) * 0x10);
}
