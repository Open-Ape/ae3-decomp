#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
struct X { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void *f5(); };
struct O { virtual void f0(); virtual void f1(); virtual X *f2(v4si); };
struct T { u8 pad[8]; u8 a8[4]; };

extern "C" {
extern v4si D_006CFDE0;
O *func_00181598(O *);

s32 func_00183E74(T *t)
{
    s32 n = 0;
    O *o = 0;
    while ((o = func_00181598(o)) != 0) {
        if (o->f2(D_006CFDE0)->f5() == t->a8) {
            n++;
        }
    }
    return n;
}
}
