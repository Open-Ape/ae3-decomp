#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

typedef struct {
    v4sf r[4];
} Matrix;

register v4sf vz asm("vf0");

/* matching device: the clip test helper (vclipw, five vnop, cfc2 of the clip flags) */
static inline s32 ClipFlags(v4sf v)
{
    s32 f;
    __asm__ volatile("vclipw.xyz %1,%1w\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2.ni %0,$vi18" : "=r"(f) : "j"(v));
    return f;
}

/* Transforms the points and tests them against the clip volume. Returns 0 when every point is inside. */
s32 func_00287CD0(const Matrix *q, const v4sf *pts, s32 n)
{
    Matrix m;
    s32 any = 0; /* planes that at least one point is outside of */
    s32 all = 0x3F; /* planes that every point is outside of */
    s32 i;

    /* matching device: volatile reads keep each row in a register, so the loop reuses the first two. */
    m.r[0] = ((const volatile v4sf *)q->r)[0];
    m.r[1] = ((const volatile v4sf *)q->r)[1];
    m.r[2] = ((const volatile v4sf *)q->r)[2];
    m.r[3] = ((const volatile v4sf *)q->r)[3];
    q = &m;

    for (i = 0; i < n; i++, pts++) {
        v4sf p = *pts;
        v4sf t, o;
        s32 f;
        t = __builtin_mips5900_vmulbc(15, q->r[0], p, 1, t);
        t = __builtin_mips5900_vmaddbc(15, t, q->r[1], p, 2, t);
        t = __builtin_mips5900_vmaddbc(15, t, q->r[2], p, 4, t);
        o = __builtin_mips5900_vmaddbc(15, t, q->r[3], p, 8, o);
        o = __builtin_mips5900_vaddbc(15, o, vz, 1, o);
        f = ClipFlags(o);
        any |= f;
        all &= f;
    }
    return all ? 1 : (any & 0x3F) != 0;
}
