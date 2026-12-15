#include "common.h"

typedef int v4si_1EC550 __attribute__((vector_size(16)));
typedef float v4sf_1EC550 __attribute__((vector_size(16)));
static inline v4si_1EC550 Vec4_1EC550(f32 x, f32 y, f32 z, f32 w)
{
    v4si_1EC550 xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

typedef struct {
    v4si_1EC550 a;
    v4sf_1EC550 b;
    s32 f20;
    f32 f24;
} S_1EC550;

void func_001EC550(S_1EC550 *p) {
    register v4sf_1EC550 vf0 asm("vf0");
    p->a = Vec4_1EC550(1.0f, 1.0f, 0.0f, 0.0f);
    p->b = vf0;
    p->f20 = 0;
    p->f24 = 1.0f;
}
