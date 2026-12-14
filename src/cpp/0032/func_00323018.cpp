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
    s128 f40;
    int f50;
    u8 gap54[0x10];
    int f64;
    u8 gap68[0x8];
};
extern "C" {
void *_Znwj(unsigned);
extern const s128 D_00709970;
extern const Pair D_00709980;
extern char D_006B1B50[];
}

extern "C" State *func_00323018(Owner *owner)
{
    State *p = (State *)_Znwj(0x70);
    p->key = D_00709970;
    p->target = owner;
    p->vtable = D_006B1B50;
    int first = D_00709980.a;
    int second = D_00709980.b;
    p->range.a = first;
    p->range.b = second;
    p->count = 0;
    p->f28 = false;
    p->f29 = false;
    p->f2A = false;
    p->f40 = 0;
    p->f50 = 0;
    p->f64 = 0;
    return p;
}
