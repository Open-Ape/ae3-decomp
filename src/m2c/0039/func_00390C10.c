// func_00390C10: per-frame update of three VU vectors from a phase x (sin/cos-style helpers func_0036DBF4 /
// func_0036DA14): D_00699DB0 = (1, 1, f(t*8)*0.03, 0), D_00699DA0 = (1, 1, g(x*pi)*6.9115, 0),
// D_00699D90 = (g(x*9.5504)*0.2, g(x*9.2991)*0.2, 0, 0). Neighbour of func_00390B0C (same globals, same helper).
// The (1.0f, 1.0f) pair is packed from the integer bits of 1.0f: an s32 input lets local-alloc tie the ppacw
// input and output (retail "lui s0,0x3f80; ppacw s0,s0,s0"); an f32 1.0f input is not tied and lands in t7.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* (1.0f, 1.0f, z, w) */
static inline v4si Vec4One(f32 z, f32 w)
{
    v4si xy, zw;
    s32 one = 0x3F800000; /* 1.0f */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(one), "r"(one));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

extern v4si D_00699D90;
extern v4si D_00699DA0;
extern v4si D_00699DB0;
void func_00391184(f32);
f32 func_0041D658(f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);

void func_00390C10(f32 x)
{
    f32 t;

    func_00391184(x);
    t = x * 0.1f;
    if (x < 0.5f) {
        t += (1.0f - func_0036DBF4(x * 6.2831855f)) * 0.25f;
    } else {
        t += 0.9f - func_0036DBF4((x - 0.5f) * 3.1415927f) * 0.4f;
    }
    D_00699DB0 = Vec4One(func_0041D658(t * 8.0f) * 0.03f, 0.0f);
    D_00699DA0 = Vec4One(func_0036DA14(x * 3.1415927f) * 6.9115038f, 0.0f);
    D_00699D90 = Vec4(func_0036DA14(x * 9.550442f) * 0.2f, func_0036DA14(x * 9.299114f) * 0.2f, 0.0f, 0.0f);
}
