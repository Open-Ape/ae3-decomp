#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

typedef struct {
    u128 r[4];
} Matrix;

register v4sf vz asm("vf0");

/* matching device: the clip test helper (vclipw, five vnop, cfc2 of the clip flags) */
static inline s32 ClipFlags(v4sf v)
{
    s32 f;
    __asm__ volatile("vclipw.xyz %1,%1w\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2.ni %0,$vi18" : "=r"(f) : "j"(v));
    return f;
}

/* Whether at least one of n points lies outside of the view; debug texts outside are not drawn. */
s32 debugDraw_isAnyPointClipped(const Matrix *q, const v4sf *pts, s32 n)
{
    Matrix m;
    s32 i;

    /* matching device: volatile row copy keeps the lq/sq pairs in order */
    ((volatile u128 *)m.r)[0] = ((const volatile u128 *)q->r)[0];
    ((volatile u128 *)m.r)[1] = ((const volatile u128 *)q->r)[1];
    ((volatile u128 *)m.r)[2] = ((const volatile u128 *)q->r)[2];
    ((volatile u128 *)m.r)[3] = ((const volatile u128 *)q->r)[3];
    q = &m;

    for (i = 0; i < n; i++, pts++) {
        v4sf p = *pts;
        v4sf t, o;
        t = __builtin_mips5900_vmulbc(15, (v4sf)q->r[0], p, 1, t);
        t = __builtin_mips5900_vmaddbc(15, t, (v4sf)q->r[1], p, 2, t);
        t = __builtin_mips5900_vmaddbc(15, t, (v4sf)q->r[2], p, 4, t);
        o = __builtin_mips5900_vmaddbc(15, t, (v4sf)q->r[3], p, 8, o);
        o = __builtin_mips5900_vaddbc(15, o, vz, 1, o);
        if (ClipFlags(o) & 0x3F)
            return 1;
    }
    return 0;
}
