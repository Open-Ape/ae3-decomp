#include "common.h"
#include "m2c_macros.h"

extern void *D_00693A1C;

s32 func_002C3368(void) {
    s32 var_v0;

    var_v0 = 0;
    if (D_00693A1C != NULL) {
        var_v0 = M2C_FIELD(D_00693A1C, s32 *, 0x29C);
    }
    return var_v0;
}
