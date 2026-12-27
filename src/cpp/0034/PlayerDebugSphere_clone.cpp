#include "common.h"

struct State {
    void *vtable;
    s32 f4;
    s128 f10;
    f32 f20;
};
extern "C" void *_Znwj(unsigned);
extern "C" char PlayerDebugSphere_vtable[];

extern "C" State *PlayerDebugSphere_clone(const State *src)
{
    State *p = (State *)_Znwj(0x30);
    p->f4 = src->f4;
    p->vtable = PlayerDebugSphere_vtable;
    p->f10 = src->f10;
    p->f20 = src->f20;
    return p;
}
