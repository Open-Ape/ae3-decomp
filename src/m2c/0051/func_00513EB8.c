#include "common.h"
#include "m2c_macros.h"

s32 func_00513EB8(void *arg0, s32 arg1, void *arg2, s32 arg3) {
    s32 var_a1;
    void *var_v0;

    var_a1 = arg1;
    var_v0 = arg0;
loop_1:
    if (var_a1 != 0) {
        var_a1 -= 1;
        if (var_v0 != NULL) {
            M2C_FIELD(var_v0, s128 *, 0) = (s128) M2C_FIELD(arg2, s128 *, 0);
            M2C_FIELD(var_v0, s128 *, 0x10) = (s128) M2C_FIELD(arg2, s128 *, 0x10);
            M2C_FIELD(var_v0, s128 *, 0x20) = (s128) M2C_FIELD(arg2, s128 *, 0x20);
        }
        var_v0 += 0x30;
        goto loop_1;
    }
    return (s32) var_v0;
}
