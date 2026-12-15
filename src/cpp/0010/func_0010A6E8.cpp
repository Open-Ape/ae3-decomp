#include "common.h"

struct S { u8 pad[0xB]; bool bB; bool bC; u8 pad2[3]; s32 i10; u8 pad3[4]; f32 f18; s32 i1C; };
extern "C" {
void func_0010A71C(S *);

void func_0010A6E8(S *p)
{
    p->bB = false;
    p->i1C = 0;
    p->i10 = 0;
    p->bC = false;
    p->f18 = 1.0f;
    func_0010A71C(p);
}
}
