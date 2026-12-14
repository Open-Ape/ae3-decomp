#include "common.h"

struct Owner { int field; void *target; };
struct Pair { int a, b; };
struct State {
    void *vtable;
    s128 key;
    void *target;
    int count;
    bool f28, f29, f2A;
    Pair range;
    u8 gap34[16];
    bool f44;
    bool f45;
    bool f46;
    u8 tail[0x50 - 0x47];
};
extern "C" {
void *_Znwj(unsigned);
extern const s128 D_00710B20;
extern const Pair D_00710B30;
extern char D_006B3640[];
}

extern "C" State *func_0033EA10(Owner *owner)
{
    State *p = (State *)_Znwj(0x50);
    p->f46 = 0;
    p->key = D_00710B20;
    p->target = owner;
    p->vtable = D_006B3640;
    /* matching device: keep the range address and its two words in separate live intervals */
    register int first asm("t5") = D_00710B30.a;
    register const Pair *pair asm("t4") = &D_00710B30;
    register int second asm("t4") = pair->b;
    p->range.a = first;
    p->range.b = second;
    /* matching device: sequence resets after the range */
    asm volatile("" ::: "memory");
    p->f28 = 0;
    p->f29 = 0;
    p->f2A = 0;
    p->f44 = 0;
    p->f45 = 0;
    p->count = 0;
    return p;
}
