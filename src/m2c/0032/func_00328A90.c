#include "common.h"

void *func_0041B800(s32);
void func_0058C400(void *, s32);

void *func_00328A90(s32 arg0) {
    s32 var_s1;
    void *temp_v0;
    void *var_s0;

    var_s1 = arg0;
    temp_v0 = func_0041B800(0x170);
    var_s0 = temp_v0;
    func_0058C400(temp_v0, var_s1);
    return var_s0;
}
