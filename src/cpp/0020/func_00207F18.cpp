#include "common.h"

struct Name { u128 q[2]; Name() { q[0] = 0; q[1] = 0; } };
struct Obj { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); };

extern Obj *D_006478E0;
extern Name D_006478F0;

extern "C" void func_00207F18(void)
{
    if (D_006478E0 != 0) {
        D_006478E0->f7();
    }
    D_006478E0 = 0;
    D_006478F0 = Name();
}
