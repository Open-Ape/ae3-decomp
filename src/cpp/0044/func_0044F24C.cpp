#include "common.h"

struct State {
    void *vtable;
    s32 f4;
    s32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
};
extern "C" void *_Znwj(unsigned);
extern "C" char D_006A3848[];

extern "C" State *func_0044F24C(const State *src)
{
    State *p = (State *)_Znwj(0x18);
    p->f4 = src->f4;
    p->vtable = D_006A3848;
    p->fC = src->fC;
    p->f10 = src->f10;
    p->f8 = src->f8;
    p->f14 = src->f14;
    /* matching device: reserve t5 across this operation */
    __asm__ volatile ("" ::: "$13");
    return p;
}
