#include "common.h"

struct Owner { int field; Owner *target; u8 pad[0x848]; u8 solo; };
struct Pair { int a, b; };
struct State {
    void *vtable;
    s128 key;
    Owner *target;
    int count;
    bool f28, f29, f2A;
    Pair range;
    f32 f34;
    f32 f38;
    u8 f3C;
    u8 gap3D[0x3];
};
extern "C" {
void *_Znwj(unsigned);
extern const s128 D_00710B00;
extern const Pair D_00710B10;
extern char D_006B3660[];
}

extern "C" State *func_0033E930(Owner *owner, u8 x, f32 firstValue, f32 secondValue)
{
    State *p = (State *)_Znwj(0x40);
    p->key = D_00710B00;
    p->target = owner;
    p->vtable = D_006B3660;
    int first = D_00710B10.a;
    int second = D_00710B10.b;
    p->range.a = first;
    p->range.b = second;
    p->count = 0;
    p->f28 = false;
    p->f29 = false;
    p->f2A = false;
    p->f34 = firstValue;
    p->f38 = secondValue;
    p->f3C = x;
    return p;
}
