#include "common.h"

typedef int v4si_390A54 __attribute__((vector_size(16)));
static inline v4si_390A54 Vec4_390A54(f32 x, f32 y, f32 z, f32 w)
{
    v4si_390A54 xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

extern v4si_390A54 D_00699DB0;
extern v4si_390A54 D_00699D90;

void func_00391184(f32);
f32 func_0041D658(f32);
f32 func_0036DA14(f32);

void func_00390A54(f32 t)
{
    func_00391184(t);
    D_00699DB0 = Vec4_390A54(1.0f, 1.0f, func_0041D658(t * 8.0f) * 0.03f, 0.0f);
    D_00699D90 = Vec4_390A54(0.0f, func_0036DA14(t * 6.2831855f) * -0.5f, 0.0f, 0.0f);
}
