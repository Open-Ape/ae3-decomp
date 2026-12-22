/* func_0016E788: works out a placement at time t. Three vector curves give the position, the angles in turns and the
   scale. The rotation is Z * (X * Y), and the position becomes the last row. Field names are guesses. */
/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins. */
#include "common.h"

namespace PlacementCurves {

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 zw, xy;
    /* matching device: pack the scalar words of each half directly. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline f32 getX(s128 v)
{
    f32 f;
    /* matching device: extract the low word into a general register. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 getY(s128 v) { return getX((s128)__builtin_mips5900_prot3w((Words)v)); }
static inline f32 getZ(s128 v) { return getX((s128)__builtin_mips5900_pcpyud((Pair)v, (Pair)(s128)0)); }
static inline f32 getW(s128 v)
{
    return getX((s128)__builtin_mips5900_prot3w((Words)__builtin_mips5900_pcpyud((Pair)v, (Pair)(s128)0)));
}

struct Matrix;
struct Curve;
extern "C" {
f32 func_0049DAC0(Curve *curve, f32 t, f32 base, f32 delta);
/* matching device: the definitions of the four lane functions take a float or word vector, which arrives in the same
   register. */
f32 func_0044C39C(s128);
f32 func_0044C3A8(s128);
f32 func_0044C3B8(s128);
f32 func_0049E974(s128);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_0044C3C8(s128, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
/* matching device: the definitions take the matrices as plain vector or void pointers. */
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00441F40(Matrix *);
}

struct Matrix {
    s128 r[4];
};

struct Curve {
    f32 (*fn)(f32);
    u8 reverse, invert;

    f32 eval(f32 t, f32 base, f32 delta)
    {
        if (reverse)
            t = 1.0f - t;
        f32 v = fn(t);
        f32 k;
        if (invert)
            k = 1.0f - v;
        else
            k = v;
        return base + delta * k;
    }
};

struct VectorCurve {
    s128 from, delta;
    Curve *curves;

    /* The base lanes are unpacked here; value() asks the lane functions for them. */
    s128 position(f32 t)
    {
        f32 x = curves[0].eval(t, getX(from), func_0044C39C(delta));
        f32 dy = func_0044C3A8(delta);
        f32 y = func_0049DAC0(&curves[1], t, getY(from), dy);
        f32 dz = func_0044C3B8(delta);
        f32 z = func_0049DAC0(&curves[2], t, getZ(from), dz);
        f32 dw = func_0049E974(delta);
        f32 w = func_0049DAC0(&curves[3], t, getW(from), dw);
        return func_0044BD3C(x, y, z, w);
    }

    s128 value(f32 t, f32 x)
    {
        f32 dy = func_0044C3A8(delta);
        f32 y = func_0049DAC0(&curves[1], t, func_0044C3A8(from), dy);
        f32 dz = func_0044C3B8(delta);
        f32 z = func_0049DAC0(&curves[2], t, func_0044C3B8(from), dz);
        f32 dw = func_0049E974(delta);
        f32 w = func_0049DAC0(&curves[3], t, func_0049E974(from), dw);
        return func_0044BD3C(x, y, z, w);
    }
};

/* matching device: a macro, so that the X curve is addressed from the object that holds it. */
#define EVAL_X(c, t) (c).curves[0].eval(t, getX((c).from), func_0044C39C((c).delta))

struct Transform {
    s128 rows[4];
    Vec size;
    void set(const Matrix &m, Vec s)
    {
        s128 r0 = m.r[0], r1 = m.r[1], r2 = m.r[2], r3 = m.r[3];
        rows[0] = r0;
        rows[1] = r1;
        rows[2] = r2;
        rows[3] = func_0044C3C8(r3, 1.0f);
        size = s;
    }
};

struct Placement {
    VectorCurve position, angle, scale;
    Transform out;
};

static inline void rotateX(Matrix &m, f32 a)
{
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    s128 r0 = vec4(1.0f, 0.0f, 0.0f, 0.0f), r1 = func_0044BD3C(0.0f, c, s, 0.0f),
         r2 = func_0044BD3C(0.0f, -s, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0] = r0;
    m.r[1] = r1;
    m.r[2] = r2;
    m.r[3] = r3;
}

static inline void rotateY(Matrix &m, f32 a)
{
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    s128 r0 = vec4(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0] = r0;
    m.r[1] = r1;
    m.r[2] = r2;
    m.r[3] = r3;
}

static inline void rotateZ(Matrix &m, f32 a)
{
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    s128 r0 = vec4(c, s, 0.0f, 0.0f), r1 = func_0044BD3C(-s, c, 0.0f, 0.0f),
         r2 = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0] = r0;
    m.r[1] = r1;
    m.r[2] = r2;
    m.r[3] = r3;
}

static inline void multiply(Matrix &r, const Matrix &a, const Matrix &b)
{
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
}

extern "C" void func_0016E788(Placement *self, f32 t)
{
    Matrix x, y, z, m, p;
    /* matching device: one-element arrays keep the four vectors in memory. */
    s128 position[1], angle[1], size[1], origin[1];
    s128 value = self->position.position(t);
    position[0] = value;

    /* The position with W set to one. */
    Words low;
    /* matching device: pack the new lane with the low word of the vector. */
    asm("ppacw %0,%1,%2" : "=r"(low) : "r"(1.0f), "r"(value));
    /* matching device: fixed register for the upper half. */
    register Pair high asm("$15") = (Pair)__builtin_mips5900_prot3w(low);
    s128 moved = (s128)__builtin_mips5900_pcpyld((Pair)high, (Pair)value);
    /* matching device: no code. The angle curve is read after the new vector is complete, and t7 stays taken. */
    asm("" : "+m"(self->angle.from), "+m"(self->angle.delta) : "r"(moved) : "$15");
    Curve *curve = self->angle.curves;
    /* matching device: fixed register for the base value. */
    register s128 from asm("$13") = self->angle.from;
    s128 delta = self->angle.delta;
    /* matching device: no code. The new vector is stored after the base value is read. */
    asm("" : "=r"(moved) : "0"(moved), "r"(from), "m"(position[0]));
    origin[0] = moved;
    f32 fx = getX(from);
    angle[0] = self->angle.value(t, curve->eval(t, fx, func_0044C39C(delta)));

    /* matching device: the result and the output are reached through pointers. */
    Matrix *result = &m;
    Transform *out = &self->out;
    Vec turns = (Vec)vec4(6.2831855f, 6.2831855f, 6.2831855f, 0.0f);
    s128 a = (s128)__builtin_mips5900_vmul(15, *(Vec *)&angle[0], turns, turns);
    f32 angleX = getX(a);
    func_00441F40(&x);
    rotateX(x, angleX);
    func_00441F40(&y);
    rotateY(y, getY(a));
    func_00441F40(&z);
    rotateZ(z, getZ(a));
    multiply(p, x, y);
    multiply(*result, z, p);
    result->r[3] = origin[0];
    size[0] = self->scale.value(t, EVAL_X(self->scale, t));
    out->set(*result, (Vec)size[0]);
}

} // namespace PlacementCurves
