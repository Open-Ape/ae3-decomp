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
    int f38;
    int f3C;
    int f40;
    u8 gap44[0xC];
};
extern "C" {
void *_Znwj(unsigned);
extern const s128 D_007105F0;
extern const Pair D_00710600;
extern char D_006B3490[];
}

extern "C" State *func_0033E038(Owner *owner, int x, int y)
{
    State *p = (State *)_Znwj(0x50);
    p->key = D_007105F0;
    p->target = owner;
    p->vtable = D_006B3490;
    int first = D_00710600.a;
    int second = D_00710600.b;
    p->range.a = first;
    p->range.b = second;
    p->count = 0;
    p->f28 = false;
    p->f29 = false;
    p->f2A = false;
    p->f34 = y;
    p->f38 = 0;
    p->f3C = 0;
    p->f40 = x;
    return p;
}
