#include "common.h"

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
struct S { u8 pad[8]; void *h8; };

extern "C" {
void func_002782E0(void *);

s32 func_001B9EC8(S *p, A *a)
{
    a->o->f7(a, a->h0);
    if (p->h8 != 0) {
        func_002782E0(p->h8);
    }
    return 0;
}
}
