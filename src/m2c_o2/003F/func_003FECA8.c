#include "common.h"

s32 *func_00400920();
s32 func_00400900(s32);

void func_003FECA8(s32 arg0, s32 arg1, s32 arg2) {
    s32 *p;

    p = func_00400920(arg0);
    if (func_00400900(arg0) != 0) {
        *(s16 *)((u8 *)p + 0x7C) = arg1;
        *(s16 *)((u8 *)p + 0x7E) = arg2;
        p[0] |= 0x100;
    }
}
