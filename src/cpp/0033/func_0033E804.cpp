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
    int f34;
    f32 f38;
    f32 f3C;
    u8 gap40[0x4];
    int f44;
    u8 gap48[0x8];
};
extern "C" {
void *_Znwj(unsigned);
extern const s128 D_00710AE0;
extern const Pair D_00710AF0;
extern char D_006B3680[];
}

extern "C" State *func_0033E804(Owner *owner, int x, f32 firstValue, f32 secondValue)
{
    State *p = (State *)_Znwj(0x50);
    p->key = D_00710AE0;
    p->target = owner;
    p->vtable = D_006B3680;
    int first = D_00710AF0.a;
    int second = D_00710AF0.b;
    p->range.a = first;
    p->range.b = second;
    p->count = 0;
    p->f28 = false;
    p->f29 = false;
    p->f2A = false;
    p->f34 = 0;
    p->f38 = firstValue;
    p->f3C = secondValue;
    p->f44 = x;
    return p;
}
