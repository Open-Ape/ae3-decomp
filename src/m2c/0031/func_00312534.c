#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
void *func_0041B800();                       /* extern */
void func_00568AA0(void *, s32, s32);            /* extern */

void *func_00312534(s32 arg0, s32 arg1) {
    s32 var_s0;
    s32 var_s2;
    void *temp_v0;
    void *var_s1;

    var_s0 = arg0;
    var_s2 = arg1;
    temp_v0 = func_0041B800(0xB0);
    var_s1 = temp_v0;
    func_00568AA0(temp_v0, var_s0, var_s2);
    return var_s1;
}
