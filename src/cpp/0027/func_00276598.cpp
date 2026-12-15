#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

extern "C" {
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
u8 func_00276538(void *, u128);

u8 func_00276598(void *self, f32 angle)
{
    f32 zero = 0.0f;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    return func_00276538(self, MakeVec4(s, zero, c, zero));
}
}
