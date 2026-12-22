#include "common.h"
#include "m2c_macros.h"

void func_0025B30C(void *arg0, s32 arg1) {
    s32 var_a1;

    var_a1 = arg1;
    if (var_a1 == -1) {
        var_a1 = M2C_FIELD(arg0, s32 *, 0x40);
    }
    M2C_FIELD(arg0, s32 *, 0x324) = var_a1;
}
