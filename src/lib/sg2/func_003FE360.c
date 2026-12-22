#include "common.h"

s32 func_00400900(s32 arg0);
s32 *func_00400920(s32 arg0);
s32 func_00400890(s32 arg0);
s32 func_004007C8(u32 arg0);
void func_003FFAE8(u32 arg0, s32 arg1);
void func_003FFBD0(u32 arg0, s32 arg1);
s32 D_0072C678;

void func_003FE360(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (func_00400900(arg1)) {
        s32 *p = func_00400920(arg1);
        s32 ch;
        s32 n;
        n = D_0072C678;
        p[2] = n;
        p[1] = arg0;
        p[3] = arg2;
        p[4] = arg3;
        p[5] = arg4;
        p[6] = arg5;
        p[0] = 1;
        D_0072C678 = n + 1;
        ch = func_00400890(arg1);
        if (func_004007C8(ch)) {
            func_003FFAE8(ch >= 24, ch < 24 ? 1 << ch : 1 << (ch - 24));
            func_003FFBD0(ch >= 24, ch < 24 ? 1 << ch : 1 << (ch - 24));
        }
    }
}
