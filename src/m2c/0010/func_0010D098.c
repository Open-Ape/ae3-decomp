#include "common.h"

typedef int v4si_10D098 __attribute__((vector_size(16)));
static inline v4si_10D098 Vec4_10D098(f32 x, f32 y, f32 z, f32 w)
{
    v4si_10D098 xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

void func_0010D098(u8 *p, f32 f) {
    *(v4si_10D098 *)(p + 0x80) = Vec4_10D098(f, f, f, 0.0f);
}
