#include "common.h"

typedef struct {
    u128 q;
    s32 a;
    void *pa;
    s32 b;
    void *pb;
    s32 c;
    void *pc;
    s32 d;
    void *pd;
} Desc_0027A9C0;

typedef struct {
    u8 pad0[0x10];
    u128 q;
    u8 pad20[0x10];
    u8 x30[0x80];
    s32 xB0;
    u8 padB4[0xC];
    u8 xC0[0x80];
    s32 x140;
    u8 pad144[0xC];
    u8 x150[0xC0];
    s32 x210;
    u8 pad214[0xC];
    u8 x220[0x100];
    s32 x320;
    u8 pad324[0xC];
    Desc_0027A9C0 desc;
} S_0027A9C0;

void func_003AF428(Desc_0027A9C0 *d);

void func_0027A9C0(S_0027A9C0 *p)
{
    func_003AF428(&p->desc);
    p->desc.a = p->xB0;
    p->desc.pa = p->x30;
    p->desc.b = p->x140;
    p->desc.pb = p->xC0;
    p->desc.c = p->x320;
    p->desc.pc = p->x220;
    p->desc.d = p->x210;
    p->desc.pd = p->x150;
    p->desc.q = p->q;
}
