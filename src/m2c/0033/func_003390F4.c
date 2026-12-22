#include "common.h"

void *func_0041B800();                       /* extern */
void func_0059FB1C(void *, s32);                 /* extern */

void *func_003390F4(s32 arg0) {
    s32 var_s1;
    void *temp_v0;
    void *var_s0;

    var_s1 = arg0;
    temp_v0 = func_0041B800(0xC0);
    var_s0 = temp_v0;
    func_0059FB1C(temp_v0, var_s1);
    return var_s0;
}
