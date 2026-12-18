#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

/* matching device: -mvu0-use-vf1-vf31 keeps the subtraction in VU0. */
static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

/* matching device: pack two scalar lanes without a stack conversion. */
static inline Words Pair(f32 x, f32 y)
{
    Words p;
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

/* matching device: form the two lane pairs separately before the last pack. */
static inline Words Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words zw = Pair(z, w);
    Words xy = Pair(x, y);
    return __builtin_mips5900_ppacw(zw, xy);
}

typedef f32 (*Curve)(f32);

/* Inferred from the callback, the fallback return and the two position loads. */
typedef struct {
    u8 pad[8];
    Curve curve;
    Words fallback;
    Vec start, end;
} Motion;

f32 func_003318A0(void *, f32);

/* matching device: copy the low word into a scalar. */
static inline f32 GetX(Words value)
{
    f32 x;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(value));
    return x;
}

/* matching device: move the upper pair down before extracting the Z lane. */
static inline f32 GetZ(Words value)
{
    return GetX((Words)__builtin_mips5900_pcpyud((Double)value, (Double)(u128)0));
}

Words func_003319C8(Motion *m, f32 elapsed)
{
    Curve curve = m->curve;
    if (!curve)
        return m->fallback;

    f32 t = func_003318A0(m, elapsed);
    /* matching device: extract X from vf1 before the subtraction reuses that register. */
    register Vec start asm("vf1") = m->start;
    Vec end = m->end;
    f32 first = GetX((Words)start);
    __asm__("" : "+j"(start) : "r"(first));
    Words delta = (Words)Sub(end, start);

    /* matching device: stage the X difference in t7 before transferring it to the FPU. */
    register f32 dx asm("t7");
    __asm__("sll %0,%1,0" : "=r"(dx) : "r"(delta));
    f32 value = dx;
    f32 x = first + value * curve(t);
    f32 z = GetZ((Words)m->start) + GetZ(delta) * curve(t);
    return Pack(x, 0, z, 0);
}
