#include "common.h"
#include "m2c_macros.h"

void *func_0041B800(s32);
void func_005AB658(void *, s32);

M2C_UNK **func_0033E9CC(s32 arg0) {
    M2C_UNK **temp_v0;
    M2C_UNK **var_s0;
    s32 var_s1;

    var_s1 = arg0;
    temp_v0 = func_0041B800(0x70);
    var_s0 = temp_v0;
    func_005AB658(temp_v0, var_s1);
    return var_s0;
}
