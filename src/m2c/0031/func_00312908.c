#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
void *func_0041B800();                       /* extern */
void func_0056C16C(void *, s32, s32, s32);       /* extern */

void *func_00312908(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    void *temp_v0;
    void *var_s0;

    var_s1 = arg0;
    var_s2 = arg1;
    var_s3 = arg2;
    temp_v0 = func_0041B800(0x90);
    var_s0 = temp_v0;
    func_0056C16C(temp_v0, var_s1, var_s2, var_s3);
    return var_s0;
}
