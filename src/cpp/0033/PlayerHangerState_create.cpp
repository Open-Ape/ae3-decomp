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
    int f34;
    u8 gap38[0x4];
    u8 f3C;
    u8 gap3D[0x3];
    int f40;
    int f44;
    u8 gap48[0x8];
};
extern "C" {
void *_Znwj(unsigned);
extern const s128 D_00710DE0;
extern const Pair D_00710DF0;
extern char PlayerHangerState_vtable[];
}

/* Creates the hanging state and records whether to begin with the reaction to a hit. */
extern "C" State *PlayerHangerState_create(Owner *owner, u8 flag)
{
    State *p = (State *)_Znwj(0x50);
    p->key = D_00710DE0;
    p->target = owner;
    p->vtable = PlayerHangerState_vtable;
    int first = D_00710DF0.a;
    int second = D_00710DF0.b;
    p->range.a = first;
    p->range.b = second;
    p->count = 0;
    p->f28 = false;
    p->f29 = false;
    p->f2A = false;
    p->f34 = 0;
    p->f3C = flag;
    p->f40 = 0;
    p->f44 = 0;
    return p;
}
