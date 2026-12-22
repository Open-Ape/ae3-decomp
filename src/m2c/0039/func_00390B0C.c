#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

extern v4si D_00699D90;
extern v4si D_00699DA0;
extern v4si D_00699DB0;
void func_00391184(f32);
f32 func_0041D658(f32);
f32 func_0036DA14(f32);

void func_00390B0C(f32 x)
{
    func_00391184(x);
    D_00699DB0 = Vec4(1.0f, 1.0f, func_0041D658(x * 8.0f) * 0.03f, 0.0f);
    D_00699DA0 = Vec4(0.0f, 0.0f, (x * 2.5f + 0.75f) * 3.1415927f, 0.0f);
    D_00699D90 = Vec4(0.0f, func_0036DA14(x * 6.2831855f) * -0.5f, 0.0f, 0.0f);
}
