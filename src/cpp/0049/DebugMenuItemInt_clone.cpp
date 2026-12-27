#include "common.h"

struct State {
    void *vtable;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
};
extern "C" void *_Znwj(unsigned);
extern "C" char DebugMenuItemInt_vtable[];

/* Makes a copy of a number line when it is added to a list of the debug menu; both lines change the same number. */
extern "C" State *DebugMenuItemInt_clone(const State *src)
{
    State *p = (State *)_Znwj(0x18);
    /* matching device: keep second field in t4 */
    register s32 second asm("t4") = src->f8;
    p->f8 = second;
    p->f4 = src->f4;
    p->vtable = DebugMenuItemInt_vtable;
    p->fC = src->fC;
    p->f10 = src->f10;
    p->f14 = src->f14;
    return p;
}
