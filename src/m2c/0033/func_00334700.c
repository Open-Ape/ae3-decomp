#include "common.h"

void func_00332428(void *, s32);
f32 func_00344DC4(void *);
void func_003497A8(void *, s32);

s32 func_00334700(void *arg0, s32 arg1) {
    f32 temp_f20;
    s32 var_s0;

    var_s0 = arg1;
    temp_f20 = func_00344DC4(arg0);
    if ((var_s0 == 0) && (temp_f20 >= 19.0f)) {
        var_s0 = 1;
        func_00332428(arg0 + 0x2E8, 1);
    }
    if (var_s0 == 1) {
        if (temp_f20 >= 32.0f) {
            var_s0 = 2;
            func_003497A8(arg0 + 0x3D0, 0xF);
        }
    }
    if ((var_s0 == 2) && (temp_f20 >= 33.0f)) {
        var_s0 = 3;
        func_00332428(arg0 + 0x2E8, 0xB);
    }
    return var_s0;
}
