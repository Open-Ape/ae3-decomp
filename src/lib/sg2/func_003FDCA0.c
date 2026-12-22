#include "common.h"

s32 func_00400890(s32 arg0);
s32 *func_00400920(s32 arg0);
s32 func_00400900(s32 arg0);
s32 func_003FDAD8(s32 arg0, s32 arg1);
s32 D_0072C678;

void func_003FDCA0(s32 arg0, s32 arg1) {
    s32 a = func_00400890(arg1);
    s32 *p = func_00400920(arg1);
    if (func_00400900(arg1)) {
        func_003FDAD8(arg0, a);
        s32 v = D_0072C678;
        p[2] = v;
        D_0072C678 = v + 1;
    }
}
