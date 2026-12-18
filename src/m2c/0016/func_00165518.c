#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack a pair of floating-point lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    /* matching device: pack a pair of floating-point lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

extern s8 D_007313A0;
extern v4si D_007313B0;
void *func_00165494(void *, s128 *, s128, s128, s128);

void *func_00165518(void *ret, s128 *a, s128 b, s128 c) {
    if (!D_007313A0) {
        D_007313B0 = Vec4(0.0f, 1.0f, 0.0f, 0.0f);
        D_007313A0 = 1;
    }
    func_00165494(ret, a, b, c, (s128)D_007313B0);
    return ret;
}
