#include "common.h"
#include "m2c_macros.h"

/* Returns the name text of one of the entries below the second child of a record of type 86 (probably a mesh) by its
 * number. */
s32 I3dNode_type86_getChild1ItemName(void *arg0, s32 arg1) {
    return M2C_FIELD(((arg1 * 0x10) + M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x18)), s32 *, 0xC);
}
