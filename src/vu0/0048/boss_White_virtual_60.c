#include "common.h"
typedef int v4si __attribute__((mode(V4SI)));
typedef float v4sf __attribute__((vector_size(16)));

extern v4si D_006B9230;

typedef struct { u8 pad[0x58]; s32 f58; u8 pad2[0xF0 - 0x5C]; v4sf fF0; u8 pad3[0x40]; v4sf f140; } boss_White;
typedef struct { u8 pad[0x30]; v4sf f30; } P_445510;
extern v4si D_006C2D60;




static inline s64 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s64 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}


static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

void boss_White_virtual_60(boss_White *a0, v4si a1, P_445510 *a2)
{
    if (Eq128(a1, D_006C2D60) && a0->f58 == 0x1) {
        v4sf d = __builtin_mips5900_vsub(0xF, a2->f30, a0->fF0, d);
        d = __builtin_mips5900_vsub(0xF, d, (v4sf)Vec4(0.0f, 2.0f, 0.0f, 0.0f), d);
        a0->f140 = d;
    }
}
