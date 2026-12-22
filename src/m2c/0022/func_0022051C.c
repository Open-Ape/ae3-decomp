#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800(s32);                   /* extern */
void func_004E5B90(void *, void *, s32);        /* extern */

M2C_UNK **func_0022051C(void *arg0, s32 arg1) {
    M2C_UNK **temp_v0;
    M2C_UNK **var_s1;
    void *var_s0;
    s32 var_s2;

    var_s0 = arg0;
    var_s2 = arg1;
    var_s1 = func_0041B800(0x50);
    func_004E5B90(var_s1, var_s0, var_s2);
    return var_s1;
}
