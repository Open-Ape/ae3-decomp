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
    u8 gap35[0x3];
    int f38;
    u8 gap3C[0x4];
};
extern "C" {
void *_Znwj(unsigned);
extern const s128 D_00710610;
extern const Pair D_00710620;
extern char D_006B3470[];
}

extern "C" State *func_0033E0CC(Owner *owner, u8 flag, int arg)
{
    State *p = (State *)_Znwj(0x40);
    p->key = D_00710610;
    p->target = owner;
    p->vtable = D_006B3470;
    int first = D_00710620.a;
    int second = D_00710620.b;
    p->range.a = first;
    p->range.b = second;
    p->count = 0;
    p->f28 = false;
    p->f29 = false;
    p->f2A = false;
    p->f34 = flag;
    p->f38 = arg;
    return p;
}
