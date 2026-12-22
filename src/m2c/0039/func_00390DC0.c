// func_00390DC0: per-frame sky/light update (mode 3 of func_00390F7C; same shape as func_00390B0C/func_00390C10).
// D_00699DB0 = (1, 1, sin(a*8)*0.03, 0); if t > 0.5: D_00699DA0 = (1, 1, u*21.99, 0) and
// D_00699D90 = (g(u*11.31)*0.3, g(u*10.68)*0.3, 0, 0) with u = t - 0.5.
// Vec4b packs xy into a temporary, copies it out (xy = v) and then reuses the temporary for zw. Because the
// temporary is overwritten after the copy, copy propagation cannot fold the copy away, which gives retail's
// "ppacw t7,s0,s0; por t5,zero,t7" (the (1,1) half is shared with the D_00699DA0 store through t5).
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline v4si Vec4b(f32 x, f32 y, f32 z, f32 w)
{
    v4si v, xy;
    __asm__("ppacw %0,%1,%2" : "=r"(v) : "r"(y), "r"(x));
    xy = v;
    __asm__("ppacw %0,%1,%2" : "=r"(v) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(v, xy);
}

extern v4si D_00699D90;
extern v4si D_00699DA0;
extern v4si D_00699DB0;
void func_00391184(f32);
f32 func_0036DBF4(f32);
f32 func_0036DA14(f32);
f32 func_0041D658(f32);

void func_00390DC0(f32 t)
{
    f32 a;
    f32 amp;
    f32 x;

    func_00391184(t);
    a = t * 0.1f;
    if (t < 0.5f) {
        a += (1.0f - func_0036DBF4(t * 6.2831855f)) * 0.25f;
    } else {
        a += 0.9f - func_0036DBF4((t - 0.5f) * 3.1415927f) * 0.4f;
    }
    D_00699DB0 = Vec4b(1.0f, 1.0f, func_0041D658(a * 8.0f) * 0.03f, 0.0f);
    if (0.5f < t) {
        f32 u = t - 0.5f;
        amp = 0.3f;
        D_00699DA0 = Vec4b(1.0f, 1.0f, u * 21.991148f, 0.0f);
        x = func_0036DA14(u * 11.309733f) * amp;
        u *= 10.681416f;
        D_00699D90 = Vec4(x, func_0036DA14(u) * amp, 0.0f, 0.0f);
    }
}
