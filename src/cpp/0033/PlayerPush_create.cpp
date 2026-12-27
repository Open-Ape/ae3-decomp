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
    u8 gap34[4];
    s32 f38;
    u8 tail[0x40 - 0x3C];
};
extern "C" {
void *_Znwj(unsigned);
extern const s128 D_00710E00;
extern const Pair D_00710E10;
extern char PlayerPush_vtable[];
}

/* Makes the state in which the player pushes an object; called when he runs against it. */
extern "C" State *PlayerPush_create(Owner *owner)
{
    State *p = (State *)_Znwj(0x40);
    p->key = D_00710E00;
    p->target = owner;
    p->vtable = PlayerPush_vtable;
    p->f38 = 0;
    int first = D_00710E10.a;
    int second = D_00710E10.b;
    p->range.a = first;
    p->range.b = second;
    /* matching device: order reset stores after the range copy */
    asm volatile("" ::: "memory");
    p->f28 = 0;
    p->f29 = 0;
    p->f2A = 0;
    p->count = 0;
    return p;
}
