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
    u8 gap38[0xC];
    f32 f44;
    int f48;
    int f4C;
};
extern "C" {
void *_Znwj(unsigned);
extern const s128 D_0070FC20;
extern const Pair D_0070FC30;
extern char D_006B3378[];
}

extern "C" State *func_0033CE08(Owner *owner, int arg)
{
    State *p = (State *)_Znwj(0x50);
    p->key = D_0070FC20;
    p->target = owner;
    p->vtable = D_006B3378;
    int first = D_0070FC30.a;
    int second = D_0070FC30.b;
    p->range.a = first;
    p->range.b = second;
    p->count = 0;
    p->f28 = false;
    p->f29 = false;
    p->f2A = false;
    p->f34 = arg;
    p->f44 = -1.0f;
    p->f48 = 0;
    p->f4C = 0;
    return p;
}
