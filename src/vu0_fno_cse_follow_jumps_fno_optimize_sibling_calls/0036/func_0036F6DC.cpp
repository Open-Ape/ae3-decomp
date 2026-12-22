/* matching device: keep the calls on the two short paths as plain calls, and let each block form its own differences. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

struct Matrix { v4sf row[4]; };

/* A cubic through four control points; the names are inferred from the evaluators that follow. */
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
void func_0036F5F4(Curve *, u128, u128, u128, s32) throw();
}

static inline v4sf subtract(v4sf a, v4sf b) { return __builtin_mips5900_vsub(15, a, b, a); }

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

static inline f32 distanceSquared(const u128 &from, const u128 &to)
{
    return lengthSquared(subtract((v4sf)to, (v4sf)from));
}

static inline bool crowded(u128 a, u128 b, u128 c)
{
    return distanceSquared(a, b) < 1.0f || distanceSquared(b, c) < 1.0f;
}

static inline v4sf Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack scalar lanes without a memory round trip. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (v4sf)__builtin_mips5900_ppacw(zw, xy);
}

/* Sets the four control points. When two neighbours are less than one unit apart, one of them is left out and the
   three-point version sets the curve instead. */
extern "C" void func_0036F6DC(Curve *self, u128 a, u128 b, u128 c, u128 d, s32 closed)
{
    if (crowded(a, b, c)) {
        func_0036F5F4(self, a, c, d, closed);
    } else if (distanceSquared(c, d) < 1.0f) {
        func_0036F5F4(self, a, b, d, closed);
    } else {
        self->points[0] = a;
        self->points[1] = b;
        self->points[2] = c;
        self->points[3] = d;
        s32 mode = closed ? 3 : 1;
        self->mode = mode;
        self->coeff = &D_00744DD0[mode * 2];
        self->deltas[0] = subtract((v4sf)b, (v4sf)a);
        self->deltas[1] = subtract((v4sf)c, (v4sf)b);
        self->deltas[2] = subtract((v4sf)d, (v4sf)c);
        self->deltas[3] = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
        self->t = 0.0f;
        self->valid = 0;
    }
}
