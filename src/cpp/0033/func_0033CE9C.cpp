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
    u8 f34;
    u8 gap35[3];
    int f38;
    int f3C;
    int f40;
    int f44;
    void *f48;
};
extern "C" {
void *_Znwj(unsigned);
void *func_0033CB9C(Owner *);
extern const s128 D_0070FC40;
extern const Pair D_0070FC50;
extern char D_006B3358[];
}

extern "C" State *func_0033CE9C(Owner *owner, u8 flag)
{
    State *p = (State *)_Znwj(0x50);
    p->key = D_0070FC40;
    p->target = owner;
    p->vtable = D_006B3358;
    int first = D_0070FC50.a;
    int second = D_0070FC50.b;
    p->range.a = first;
    p->range.b = second;
    p->count = 0;
    p->f28 = false;
    p->f29 = false;
    p->f2A = false;
    p->f34 = flag;
    p->f38 = 4;
    p->f40 = 0;
    p->f44 = 0;
    p->f48 = func_0033CB9C(owner);
    return p;
}
