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
    u8 gap38[0x4];
    bool f3C;
    u8 gap3D[0x3];
};
extern "C" {
void *_Znwj(unsigned);
extern const s128 D_0070FC00;
extern const Pair D_0070FC10;
extern char D_006B3398[];
}

extern "C" State *func_0033CD88(Owner *owner, int arg)
{
    State *p = (State *)_Znwj(0x40);
    p->key = D_0070FC00;
    p->target = owner;
    p->vtable = D_006B3398;
    int first = D_0070FC10.a;
    int second = D_0070FC10.b;
    p->range.a = first;
    p->range.b = second;
    p->count = 0;
    p->f28 = false;
    p->f29 = false;
    p->f2A = false;
    p->f34 = arg;
    p->f3C = false;
    return p;
}
