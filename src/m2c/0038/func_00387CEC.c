#include "common.h"
#include "m2c_macros.h"

s32 **func_0041B800();           /* extern */

void func_00385964(void *, s32, void *);
M2C_UNK **func_00387CEC(s32 arg0, void *arg1) {
    M2C_UNK **temp_v0;
    M2C_UNK **var_s1;
    s32 var_s0;
    void *var_s2;

    temp_v0 = func_0041B800(0x150);
    func_00385964(temp_v0, arg0, arg1);
    return temp_v0;
}
