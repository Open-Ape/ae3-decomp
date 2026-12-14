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
    u8 gap34[0xC];
};
extern "C" {
void *_Znwj(unsigned);
extern const s128 D_00709CF0;
extern const Pair D_00709D00;
extern char D_006B1C00[];
}

extern "C" State *func_00326128(Owner *owner)
{
    State *p = (State *)_Znwj(0x40);
    p->key = D_00709CF0;
    p->target = owner;
    p->vtable = D_006B1C00;
    /* matching device: keep the second range address separate from the first word */
    register int first asm("t3") = D_00709D00.a;
    register const Pair *pair asm("t4") = &D_00709D00;
    register int second asm("t5") = pair->b;
    p->range.a = first;
    p->range.b = second;
    p->f28 = false;
    p->f29 = false;
    p->f2A = false;
    p->count = 0;
    return p;
}
