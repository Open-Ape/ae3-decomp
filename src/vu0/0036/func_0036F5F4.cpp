/* Sets up a curve from three points: stores the points and the differences between them. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* matching device: reserve vf0 for the whole file, so that its last use does not end a life in the scheduler. */
register v4sf unit asm("vf0");

struct Matrix {
    v4sf row[4];
};

struct Curve {
    u128 points[4];
    v4sf deltas[4];
    v4sf output[2];
    Matrix *coeff;
    f32 t;
    s32 valid;
    s32 mode;
};

extern "C" {
extern Matrix D_00744DD0[];
}

static inline v4sf subtract(v4sf a, v4sf b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline v4sf add(v4sf a, v4sf b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline v4sf scale(v4sf a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }

static inline f32 lengthSquared(v4sf v)
{
    v = __builtin_mips5900_vmul(15, v, v, v);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    f32 x;
    /* matching device: read the low lane without converting it. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline v4si pack(f32 low, f32 high)
{
    v4si pair;
    /* matching device: pack two scalar lanes without a memory round trip. */
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(high), "r"(low));
    return pair;
}

static inline v4sf Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si zw = pack(z, w);
    v4si xy = pack(x, y);
    return (v4sf)__builtin_mips5900_ppacw(zw, xy);
}

static inline u128 bits(v4sf v) { return (u128)v; }

static inline v4sf middleOf(v4sf a, v4sf b)
{
    f32 half = 0.5f;
    v4sf x = scale(a, half);
    /* matching device: scale the second point after the first. */
    asm("" : "+j"(half) : "j"(x));
    v4sf y = scale(b, half);
    return add(x, y);
}

extern "C" void func_0036F5F4(Curve *self, u128 a, u128 b, u128 c, s32 closed)
{
    u128 middle = b;
    /* matching device: the copy in another vector type gives the end point its second VU register. */
    v4si end = (v4si)c;
    f32 near = lengthSquared(subtract((v4sf)middle, (v4sf)a));
    f32 far = lengthSquared(subtract((v4sf)end, (v4sf)a));

    /* The middle point is replaced when it is less than one unit from the start. */
    if (near < 1.0f)
        middle = bits(middleOf((v4sf)a, (v4sf)c));
    v4sf zero = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    s32 mode = closed ? 2 : 0;
    self->mode = mode;
    self->coeff = &D_00744DD0[mode * 2];
    self->valid = 0;
    self->t = 0.0f;
    self->points[0] = a;
    self->deltas[0] = subtract((v4sf)middle, (v4sf)a);
    self->points[1] = middle;
    self->deltas[1] = subtract((v4sf)end, (v4sf)middle);
    self->points[2] = c;
    self->deltas[2] = subtract(zero, (v4sf)end);
    self->points[3] = bits(zero);
    self->deltas[3] = zero;
    if (far < 1.0f)
        self->t = 1.0f;
}
