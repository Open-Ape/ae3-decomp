#include "common.h"

void *func_0041B800();                       /* extern */
void func_0059F2E8(void *, s32);                 /* extern */

void *func_00337B4C(s32 arg0) {
    s32 var_s1;
    void *temp_v0;
    void *var_s0;

    var_s1 = arg0;
    temp_v0 = func_0041B800(0x200);
    var_s0 = temp_v0;
    func_0059F2E8(temp_v0, var_s1);
    return var_s0;
}
