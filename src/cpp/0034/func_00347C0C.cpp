#include "common.h"

struct State {
    void *vtable;
    s32 f4;
    s128 f10;
    f32 f20;
};
extern "C" void *_Znwj(unsigned);
extern "C" char D_006B38B8[];

extern "C" State *func_00347C0C(const State *src)
{
    State *p = (State *)_Znwj(0x30);
    p->f4 = src->f4;
    p->vtable = D_006B38B8;
    p->f10 = src->f10;
    p->f20 = src->f20;
    return p;
}
