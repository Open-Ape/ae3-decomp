#include "common.h"

typedef int v4si_105E18 __attribute__((vector_size(16)));
static inline v4si_105E18 Vec4_105E18(f32 x, f32 y, f32 z, f32 w)
{
    v4si_105E18 xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

typedef struct { u8 pad[0x24]; f32 x; f32 y; f32 z; } S_105E18;

v4si_105E18 func_00105E18(S_105E18 *p) {
    return Vec4_105E18(p->x, p->y, p->z, 0.0f);
}
