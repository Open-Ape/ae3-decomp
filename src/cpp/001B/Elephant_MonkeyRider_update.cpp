#include "common.h"
#include "game/enemies/Elephant_MonkeyRider.h"

struct A;
struct O {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual s32 f7(A *, s32);
};
struct A { s32 h0; O *o; };

extern "C" {
void Puppet_update(void *);

/* Moves the riding monkey on by one frame: its state and its model. */
s32 Elephant_MonkeyRider_update(Elephant_MonkeyRider *p, A *a)
{
    a->o->f7(a, a->h0);
    if (p->unknown_8 != 0) {
        Puppet_update(p->unknown_8);
    }
    return 0;
}
}
