#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

extern s8 D_007313A0;
extern v4si D_007313B0;
void func_00165494(void *, s32, s32, s32, v4si);

void *func_00165518(void *ret, s32 a, s32 b, s32 c) {
    if (!D_007313A0) {
        D_007313B0 = Vec4(0.0f, 1.0f, 0.0f, 0.0f);
        D_007313A0 = 1;
    }
    func_00165494(ret, a, b, c, D_007313B0);
    return ret;
}
