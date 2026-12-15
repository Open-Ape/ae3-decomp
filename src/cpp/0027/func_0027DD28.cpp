// func_0027DD28 / func_0027DD50: constructor (C2 / C1) of the class whose vtable is at 0x006AF730
#include "common.h"

typedef int v4si_27DD28 __attribute__((vector_size(16)));
static inline v4si_27DD28 Vec4_27DD28(f32 x, f32 y, f32 z, f32 w)
{
    v4si_27DD28 xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct C_006AF730 {
    C_006AF730();
    virtual void f0();
    virtual void f1();
    virtual void f2();
    s32 pad4[3];
    v4si_27DD28 v;
};

C_006AF730::C_006AF730() {
    v = Vec4_27DD28(0.0f, 1000.0f, 1000.0f, 0.0f);
}
