#include "common.h"

extern s32 D_00698220[];
s32 func_005B9C10(s32, s32, s32 *, s32);
s32 func_005B9EFC(s32 *, s32);
void func_005B9E88(void *);
s32 func_0041A3B0(s32);

void func_0036D5A8(s32 *arg0)
{
    s32 p = *arg0;
    s32 key[1];

    if (p != 0) {
        key[0] = p;
        func_005B9EFC(D_00698220, func_005B9C10(D_00698220[0], D_00698220[1], key, 0));
        func_005B9E88((void *)(p + 0x200));
        func_0041A3B0(p);
    }
}
