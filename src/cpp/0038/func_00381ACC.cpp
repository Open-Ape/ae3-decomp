#include "common.h"

/* Inferred from the three pairs of on and off keys. */
struct Name {
    s128 a, b;
    Name(const Name &n) : a(n.a), b(n.b) {}
};
struct List;
struct Target;
struct VTable {
    u8 pad[8];
    List *(*find)(Target *, s128);
};
struct Target { VTable *vt; };
struct State {
    s32 count;
    u8 first, second, third;
    Target *target;
};
extern "C" {
extern s128 D_0071AD90;
extern const Name D_0071ADA0, D_0071ADC0, D_0071ADE0, D_0071AE00, D_0071AE20, D_0071AE40;
s32 MessagePipe_take(List *, const Name &);

void func_00381ACC(State **self)
{
    ++(*self)->count;
    Target *p = (*self)->target;
    List *list = p->vt->find(p, D_0071AD90);
    if (!list)
        return;
    if (MessagePipe_take(list, Name(D_0071ADA0)))
        (*self)->first = 1;
    else if (MessagePipe_take(list, Name(D_0071ADC0)))
        (*self)->first = 0;
    if (MessagePipe_take(list, Name(D_0071ADE0)))
        (*self)->third = 1;
    else if (MessagePipe_take(list, Name(D_0071AE00)))
        (*self)->third = 0;
    if (MessagePipe_take(list, Name(D_0071AE20)))
        (*self)->second = 1;
    else if (MessagePipe_take(list, Name(D_0071AE40)))
        (*self)->second = 0;
}
}
