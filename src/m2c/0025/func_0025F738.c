#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

extern char D_006EBF20[];
s32 sscanf(const char *, const char *, ...);

v4si func_0025F738(const char *s) {
    f32 v[3];
    sscanf(s, D_006EBF20, &v[0], &v[1], &v[2]);
    return Vec4(v[0], v[1], v[2], 0.0f);
}
