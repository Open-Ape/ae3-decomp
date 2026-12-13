#include "common.h"
#include "m2c_macros.h"

extern s32 D_00692658;

void func_002B4344(s32 arg0, s32 arg1) {
    s32 *var_t6;
    s32 var_t5;

    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        var_t5 = 4;
        var_t6 = &D_00692658;
        do {
            *var_t6 = 0;
            var_t5 -= 1;
            var_t6 += 1;
        } while (var_t5 != -1);
    }
}
