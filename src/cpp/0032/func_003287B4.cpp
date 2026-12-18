#include "common.h"

/* Layout inferred from the parent pointer load and the stores after allocation. */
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
    u8 gap38[0x24];
    int f5C, f60, f64;
};
extern "C" {
void *_Znwj(unsigned);
extern const s128 D_0070B690;
extern const Pair D_0070B6A0;
extern char D_006B2158[];
}

extern "C" State *func_003287B4(Owner *owner)
{
    State *p = (State *)_Znwj(0x70);
    p->key = D_0070B690;
    p->parent = owner;
    char *table = D_006B2158;
    /* matching device: keep the first range word in t3 across the target load. */
    register int first asm("t3") = D_0070B6A0.a;
    const Pair *pair = &D_0070B6A0;
    Owner *target = owner->target;
    int second = pair->b;
    /* matching device: store the target after forming the table address and before the range. */
    asm volatile("sw %1,%0" : "=m"(p->target) : "r"(target), "r"(table), "r"(first));
    p->vtable = table;
    p->range.a = first;
    p->range.b = second;
    p->f5C = -1;
    p->count = 0;
    p->f28 = false;
    p->f29 = false;
    p->f2A = false;
    p->f64 = 0;
    return p;
}
