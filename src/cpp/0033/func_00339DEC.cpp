#include "common.h"
#include "voice_line.h"

struct Owner;
struct Pair { int a, b; };
struct State {
    void *vtable;
    s128 key;
    Owner *target;
    int count;
    bool f28;
    bool f29, f2A;
    Pair range;
    int f34;
    const void *motionName;
    int voiceLine;
};
extern "C" {
void *_Znwj(unsigned);
extern const s128 D_0070F680;
extern const Pair D_0070F690;
extern const char D_0070F698[];
extern char D_006B3210[];
}

extern "C" State *func_00339DEC(Owner *owner)
{
    State *p = (State *)_Znwj(0x40);
    p->vtable = D_006B3210;
    p->key = D_0070F680;
    int first = D_0070F690.a;
    p->f34 = 2;
    /* matching device: keep the second range bound in t3 during initialization. */
    register int second asm("t3") = D_0070F690.b;
    p->range.a = first;
    p->range.b = second;
    p->f28 = false;
    p->f29 = false;
    p->f2A = false;
    p->motionName = D_0070F698;
    p->target = owner;
    p->voiceLine = VOICE_LINE(35);
    p->count = 0;
    return p;
}
