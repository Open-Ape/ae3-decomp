#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);        /* extern */
s128 *func_0041B800();                       /* extern */
void func_00561D28(void *, s32, s32, s32);

s128 *func_0030D250(s32 arg0, s32 arg1, s32 arg2) {
    s128 *temp_v0;
    s128 *var_s1;
    s32 var_s0;
    s32 var_s2;
    s32 var_s3;

    var_s3 = arg0;
    var_s0 = arg2 & 0xFF;
    var_s2 = arg1;
    temp_v0 = func_0041B800(0x24);
    var_s1 = temp_v0;
    func_00561D28(temp_v0, var_s3, var_s2, var_s0);
    return var_s1;
}
