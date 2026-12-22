#include "common.h"

void func_001E1F5C(u32, s32);
u32 func_001E1FE4();                   /* static */

u32 func_001E1FA4(s32 arg0, const char *label) {
    s32 var_s1;
    u32 temp_v0;
    u32 var_s0;

    var_s1 = arg0;
    temp_v0 = func_001E1FE4(arg0, label);
    var_s0 = temp_v0;
    func_001E1F5C(temp_v0, var_s1);
    return var_s0;
}
