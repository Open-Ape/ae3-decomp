#include "common.h"

typedef int v4si_108548 __attribute__((vector_size(16)));
static inline v4si_108548 Vec4_108548(f32 x, f32 y, f32 z, f32 w)
{
    v4si_108548 xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

typedef struct { u8 pad[0x30]; v4si_108548 v; } S_108548;
s32 func_0032D214(void);

v4si_108548 func_00108548(void) {
    s32 s = func_0032D214();
    if (s == 0) {
        return Vec4_108548(0.0f, 0.0f, 0.0f, 0.0f);
    }
    return ((S_108548 *)s)->v;
}
