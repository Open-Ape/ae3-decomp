#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800();                   /* extern */
void func_005A008C(void *, s32);             /* extern */

M2C_UNK **func_00339748(s32 arg0) {
    M2C_UNK **temp_v0;
    M2C_UNK **var_s0;
    s32 var_s1;

    var_s1 = arg0;
    temp_v0 = func_0041B800(0xD0);
    var_s0 = temp_v0;
    func_005A008C(temp_v0, var_s1);
    return var_s0;
}
