#include "common.h"
#include "m2c_macros.h"

extern void *D_00693CA8;

s32 func_002CF258(void) {
    s32 var_v0;

    var_v0 = 1;
    if (D_00693CA8 != NULL) {
        var_v0 = M2C_FIELD(D_00693CA8, s32 *, 0x2A4) & 1;
    }
    return var_v0;
}
