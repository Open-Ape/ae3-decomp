#include "common.h"

struct O {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual s32 f4(s32, s32, s32);
};
struct B { u8 pad[0x688]; O *o; };
struct S { u8 pad[4]; B *b; bool b8; };

/* Accepts cancellation and, if the player interface is available, stops tracking the player and requests release. */
extern "C" s32 ElephantThrow_tryCancel(S *p)
{
    O *o = p->b->o;
    if (o != 0) {
        p->b8 = false;
        o->f4(0, 0, 0);
    }
    return 1;
}
