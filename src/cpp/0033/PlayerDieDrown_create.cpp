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
extern const Pair PlayerDieDrown_Step_Begin;
extern const char D_0070F698[];
extern char PlayerDieDrown_vtable[];
}

/* Makes the state of the drowning player; called when his air has run out while he swims. */
extern "C" State *PlayerDieDrown_create(Owner *owner)
{
    State *p = (State *)_Znwj(0x40);
    p->vtable = PlayerDieDrown_vtable;
    p->key = D_0070F680;
    int first = PlayerDieDrown_Step_Begin.a;
    p->f34 = 2;
    /* matching device: keep the second range bound in t3 during initialization. */
    register int second asm("t3") = PlayerDieDrown_Step_Begin.b;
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
