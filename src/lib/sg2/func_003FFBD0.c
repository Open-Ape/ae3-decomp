#include "common.h"

s32 func_004007C8(u32 arg0);
s32 DIntr(void);
s32 func_0043FBF0(void);
s32 D_0072C668[2];
s32 D_0072C658[2];



void func_003FFBD0(u32 arg0, s32 arg1) {
    if (func_004007C8(arg0)) {
        s32 old = DIntr();
        D_0072C658[arg0] &= ~arg1;
        if (old) {
            func_0043FBF0();
        }
    }
}
