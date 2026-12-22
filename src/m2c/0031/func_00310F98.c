#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);        /* extern */
s128 *func_0041B800();                       /* extern */
void func_00566AD4(void *, s32, s32);            /* extern */

s128 *func_00310F98(s32 arg0, s32 arg1) {
    s128 *temp_v0;
    s128 *var_s2;
    s32 var_s0;
    s32 var_s1;

    var_s0 = arg0;
    var_s1 = arg1 & 0xFF;
    temp_v0 = func_0041B800(0x80);
    var_s2 = temp_v0;
    func_00566AD4(temp_v0, var_s0, var_s1);
    return var_s2;
}
