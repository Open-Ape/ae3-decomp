#include "common.h"
#include "m2c_macros.h"

extern void *D_00697214;

s32 func_003391EC(void) {
    s32 var_v0;

    var_v0 = 0;
    if (D_00697214 != NULL) {
        var_v0 = M2C_FIELD(D_00697214, s32 *, 0x80);
    }
    return var_v0;
}
