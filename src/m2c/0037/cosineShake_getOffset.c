#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

f32 fastCos(f32);

/* Sideways offset of an object that trembles without end, for example before a dragged object moves; the caller lowers
 * the strength. */
void cosineShake_getOffset(v4si *out, f32 a, f32 b) {
    *out = Vec4(b * fastCos(a * 100.0f), 0.0f, 0.0f, 1.0f);
}
