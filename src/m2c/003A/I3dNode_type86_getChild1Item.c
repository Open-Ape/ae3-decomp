#include "common.h"
#include "m2c_macros.h"

/* Returns the 16-byte record of one of the entries below the second child of a record of type 86 (probably a mesh) by
 * its number, which is not checked. */
s32 I3dNode_type86_getChild1Item(void *arg0, s32 arg1) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x18) + (arg1 * 0x10);
}
