#include "common.h"

struct O { virtual s32 f0(); };
struct E { u8 b[12]; };
struct S { u8 pad[0x6E0]; O *o; u8 pad2[0x12B8]; u8 b199C; };

extern "C" {
extern E D_006D5220[];
s32 func_001AFFE4(S *);
s32 func_001AE5A0(E *, s32);

s32 func_001B0090(S *p)
{
    s32 r = func_001AE5A0(&D_006D5220[func_001AFFE4(p)], 3);
    if (p->o->f0() == 28 && p->b199C) {
        r = 3;
    }
    return r;
}
}
