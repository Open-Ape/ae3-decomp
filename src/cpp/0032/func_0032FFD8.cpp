#include "common.h"

struct Owner { int field; Owner *target; };
struct Pair { int a, b; };
struct State {
    void *vtable;
    s128 key;
    Owner *target;
    int count;
    bool f28, f29, f2A;
    Owner *parent;
    Pair range;
    bool f38;
    bool f39;
    u8 gap3A[2];
    s32 f3C;
    s32 f40;
    u8 tail[0x50 - 0x44];
};
extern "C" {
void *_Znwj(unsigned);
extern const s128 D_0070D140;
extern const Pair D_0070D150;
extern char D_006B2798[];
}

extern "C" State *func_0032FFD8(Owner *owner)
{
    State *p = (State *)_Znwj(0x50);
    p->key = D_0070D140;
    p->parent = owner;
    p->vtable = D_006B2798;
    /* matching device: keep the range address and its two words in separate live intervals */
    register int first asm("t3") = D_0070D150.a;
    register const Pair *pair asm("t4") = &D_0070D150;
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
    p->f38 = 0;
    p->f39 = 0;
    p->f3C = 0;
    p->f40 = 0;
    return p;
}
