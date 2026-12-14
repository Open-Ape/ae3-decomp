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
    int f38;
    u8 gap3C[0x4];
};
extern "C" {
void *_Znwj(unsigned);
extern const s128 D_0070C5F0;
extern const Pair D_0070C600;
extern char D_006B2600[];
}

extern "C" State *func_00329F94(Owner *owner)
{
    State *p = (State *)_Znwj(0x40);
    p->key = D_0070C5F0;
    p->parent = owner;
    p->vtable = D_006B2600;
    /* matching device: keep the range address and its two words in separate live intervals */
    register int first asm("t3") = D_0070C600.a;
    register const Pair *pair asm("t4") = &D_0070C600;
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
    return p;
}
