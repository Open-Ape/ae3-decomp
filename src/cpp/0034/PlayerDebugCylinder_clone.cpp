#include "common.h"

struct State {
    void *vtable;
    s32 f4;
    s128 f10;
    s128 f20;
    f32 f30;
    f32 f34;
    f32 f38;
};
extern "C" void *_Znwj(unsigned);
extern "C" char PlayerDebugCylinder_vtable[];

extern "C" State *PlayerDebugCylinder_clone(const State *src)
{
    State *p = (State *)_Znwj(0x40);
    s128 q1 = src->f10, q2 = src->f20;
    /* matching device: preserve scalar load order during the quadword copy */
    float last = src->f38;
    float first = src->f30;
    register float mid asm("$f2");
    asm("lwc1 %0,%1" : "=f"(mid) : "m"(src->f34));
    p->f4 = src->f4;
    p->vtable = PlayerDebugCylinder_vtable;
    p->f10 = q1;
    p->f20 = q2;
    p->f30 = first;
    p->f34 = mid;
    p->f38 = last;
    return p;
}
