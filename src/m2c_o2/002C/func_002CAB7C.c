#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038DA38(s32, s32, M2C_UNK);           /* extern */

void func_002CAB7C(s32 arg0, void *arg1) {
    s32 var_s1;
    void *var_s0;

    var_s0 = arg1;
    var_s1 = 1;
    do {
        var_s1 -= 1;
        func_0038DA38(arg0, M2C_FIELD(var_s0, s32 *, 0), 8);
        func_0038DA38(arg0, M2C_FIELD(var_s0, s32 *, 0xE0), 8);
        var_s0 += 0x10;
    } while (var_s1 >= 0);
}
