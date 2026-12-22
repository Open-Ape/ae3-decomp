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

static inline f32 GetX(v4si v) { f32 f; __asm__("sll %0,%1,0" : "=r"(f) : "r"(v)); return f; }

typedef struct {
    u8 pad[0x250]; v4sf f250;
    u8 pad2[0x690 - 0x260]; v4si f690;
    u8 pad3[0x6D4 - 0x6A0]; f32 f6D4;
#ifndef VERSION_SCPS_15096
    u8 pad4[0x750 - 0x6D8]; f32 f750;
#endif
} S;

void func_002E53CC(S *p) {
#ifdef VERSION_SCPS_15096
    f32 v = -(GetX(p->f690) * p->f6D4 * 0.01745329052f);
#else
    f32 v = -(GetX(p->f690) * p->f750 * p->f6D4 * 0.01745329052f);
#endif
    p->f250 = __builtin_mips5900_vadd(15, p->f250, (v4sf)Vec4(0.0f, v, 0.0f, 0.0f), p->f250);
}
