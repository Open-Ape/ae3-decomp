#include "common.h"
#include "m2c_macros.h"

f32 func_00105A18(s32, s32);                        /* extern */

void func_00105A58(f32 *arg0, s32 arg1, s32 arg2) {
    s32 i;
    for (i = 0; i < arg2; i++) {
        arg0[i] = func_00105A18(arg1, i);
    }
}
