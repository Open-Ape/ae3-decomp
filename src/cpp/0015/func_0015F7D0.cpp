#include "common.h"

struct S { u8 pad[0x40]; s32 x[1]; };
extern "C" {
s32 func_00166380(s32 *, s32, s32);

s32 func_0015F7D0(S *p, s32 arg1, s32 arg2)
{
    s32 status = func_00166380(p->x, arg1, arg2);
    s32 f;
    /* matching device: select the mask with movz after the call. */
    asm("move %0,$0\n\tmovz %0,%1,%2" : "=&r"(f) : "r"(0x8000), "r"(status));
    return f ? 0x8000 : 0;
}
}
