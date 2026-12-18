#include "common.h"

/* The owner byte at +0x850 initializes the last flag. */
struct Owner { u8 pad[0x850]; bool solo; };
struct Pair { int a, b; };
struct State {
    void *vtable;
    s128 key;
    Owner *target;
    int count;
    bool f28, f29, f2A;
    Pair range;
    bool flag;
};
extern "C" {
extern const s128 D_00710580;
extern const Pair D_00710590;
extern char D_006B35D0[];
}

extern "C" State *func_0033DD74(Owner *owner)
{
    State *p = (State *)operator new(sizeof(State));
    p->f28 = false;
    p->f29 = false;
    p->f2A = false;
    p->key = D_00710580;
    p->vtable = D_006B35D0;
    /* matching device: keep the range address separate from the first word. */
    register int first asm("t3") = D_00710590.a;
    register const Pair *pair asm("t4") = &D_00710590;
    /* matching device: load the owner flag in t5 before reading the second word. */
    register bool solo asm("t5") = owner->solo;
    asm("" : "+r"(solo));
    int second = pair->b;

    p->range.a = first;
    p->range.b = second;
    p->count = 0;
    p->target = owner;
    p->flag = solo;
    return p;
}
