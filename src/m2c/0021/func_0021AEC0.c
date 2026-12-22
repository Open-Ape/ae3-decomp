#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800(s32);                   /* extern */
void func_004E1EF8(void *, void *, s32, s32); /* extern */

M2C_UNK **func_0021AEC0(void *arg0, s32 arg1, s32 arg2) {
    M2C_UNK **temp_v0;
    M2C_UNK **var_s2;
    s32 var_s0;
    s32 var_s1;
    void *var_s3;

    var_s3 = arg0;
    var_s0 = arg1 & 0xFF;
    var_s1 = arg2 & 0xFF;
    var_s2 = func_0041B800(0x140);
    func_004E1EF8(var_s2, var_s3, var_s0, var_s1);
    return var_s2;
}
