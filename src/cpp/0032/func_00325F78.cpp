#include "common.h"

struct Owner { int field; Owner *target; u8 pad[0x848]; u8 solo; };
struct Pair { int a, b; };
struct State {
    void *vtable;
    s128 key;
    Owner *target;
    int count;
    bool f28, f29, f2A;
    /* Not an Owner *: retail lets this store pass the load of owner->target, so the two have different types
       (member names and this type are guesses). */
    void *owner;
    Pair range;
    int f38;
    int f3C;
    bool f40;
    int f44;
    float f48;
};
extern "C" {
void *_Znwj(unsigned);
extern const s128 D_00709CD0;
extern const Pair D_00709CE0;
extern char D_006B1BE0[];
}

extern "C" State *func_00325F78(Owner *owner, int x, int y, int z, float t)
{
    State *p = (State *)_Znwj(0x50);
    p->key = D_00709CD0;
    Owner *target = owner->target;
    p->owner = owner;
    p->f38 = x;
    p->f3C = y;
    p->f44 = z;
    p->target = target;
    p->vtable = D_006B1BE0;
    p->range.a = D_00709CE0.a;
    p->range.b = D_00709CE0.b;
    p->count = 0;
    p->f28 = false;
    p->f29 = false;
    p->f2A = false;
    p->f40 = false;
    p->f48 = t;
    return p;
}
