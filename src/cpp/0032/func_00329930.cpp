#include "common.h"

struct Owner { int field; Owner *target; u8 pad[0x848]; u8 solo; };
struct Pair { int a, b; };
struct State {
    void *vtable;
    s128 key;
    Owner *target;
    int count;
    bool f28, f29, f2A;
    Owner *parent;
    Pair range;
    u8 gap38[0x20];
    int f58;
    int f5C;
    int f60;
    int f64;
    int f68;
    int f6C;
    u8 gap70[0x10];
};
extern "C" {
void *_Znwj(unsigned);
extern const s128 D_0070C0B0;
extern const Pair D_0070C0C0;
extern char D_006B2310[];
}

extern "C" State *func_00329930(Owner *owner)
{
    State *p = (State *)_Znwj(0x80);
    p->key = D_0070C0B0;
    p->parent = owner;
    p->vtable = D_006B2310;
    /* matching device: keep the range address and its two words in separate live intervals */
    register int first asm("t3") = D_0070C0C0.a;
    register const Pair *pair asm("t4") = &D_0070C0C0;
    register Owner *target asm("t5") = owner->target;
    register int second asm("t4") = pair->b;
    p->target = target;
    p->range.a = first;
    p->range.b = second;
    /* matching device: sequence resets after the range */
    asm volatile("" ::: "memory");
    p->count = 0;
    p->f28 = false;
    p->f29 = false;
    p->f2A = false;
    p->f58 = 0;
    p->f5C = 0;
    p->f60 = 0;
    p->f64 = 0;
    p->f68 = 0;
    p->f6C = 0;
    return p;
}
