#include "common.h"
#include "m2c_macros.h"

/* Returns the name text of one of the materials of a model by its number. */
s32 I3dRoot_getMaterialName(void *arg0, s32 arg1) {
    return M2C_FIELD(((arg1 * 0x10) + M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 8)), s32 *, 0xC);
}
