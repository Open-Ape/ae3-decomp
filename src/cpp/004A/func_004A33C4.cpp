#include "common.h"
#include "m2c_macros.h"

extern "C" M2C_UNK **func_004A0EE0();

struct C {
    virtual int f0();
    virtual int f1();
    virtual int f2();
    virtual int f3();
    virtual int f4();
    virtual int f5();
    virtual int f6();
    virtual int f7();
    virtual int f8();
    virtual int f9();
    virtual int f10();
    virtual int f11();
    virtual int f12();
};
struct S {
    virtual int f0();
    virtual void f1(void *, C *);
};

extern "C" M2C_UNK **func_004A33C4(S *self, void *a1, C *a2, int, int (C::**out)())
{
    *out = &C::f9;
    if (a2->f12()) {
        self->f1(a1, a2);
        return func_004A0EE0();
    }
    return 0;
}
