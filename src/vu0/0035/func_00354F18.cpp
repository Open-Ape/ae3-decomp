/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix;
extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359E74(Matrix *, u128);
u128 func_0044C3C8(u128, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
}

struct Matrix {
    u128 x, y, z, w;
    Matrix() { func_00441F40(this); }
};

struct Basis {
    u128 x, y, z;
    Vec w;
};

struct Rows {
    Pair x, y, z;
    Vec w;
    Rows() { func_00441F40((Matrix *)this); }
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

/* The arc fields are inferred from the interpolation and update calls. */
struct Arc {
    u8 pad[0x10];
    Matrix world;
    u8 pad50[0x10];
    u128 position;
    u8 pad70[0x2C];
    f32 height;
    u8 padA0[0x10];
    u128 pivot;
    u128 axis;
    f32 angle;
};

static inline u128 WithY(u128 v, f32 y)
{
    Pair xy;
    /* matching device: replace Y without unpacking the other three lanes. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(zw, xy);
}

static inline u128 WithW(u128 v, f32 w)
{
    Words zw;
    /* matching device: interleave the new W with the original Z. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v));
    return (u128)__builtin_mips5900_pcpyld((Pair)__builtin_mips5900_prot3w(zw), (Pair)v);
}

static inline u128 Add(u128 a, u128 b)
{
    Vec t = (Vec)a;
    return (u128)__builtin_mips5900_vadd(15, t, (Vec)b, t);
}

static inline u128 Negate(u128 v)
{
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    return (u128)__builtin_mips5900_vsub(15, zero, (Vec)v, zero);
}

static inline u128 AxisAngle(u128 axis, f32 angle)
{
    f32 half = angle * 0.5f;
    f32 sine = func_0036DA14(half);
    Vec xyz = (Vec)axis;
    u128 scaled = (u128)__builtin_mips5900_vmulf(15, xyz, sine, xyz);
    return func_0044C3C8(scaled, func_0036DBF4(half));
}

static inline Rows Translation(u128 t)
{
    Rows m;
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair zero = (Pair)(u128)0;
    Pair r3 = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, zero);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = (Pair)r0;
    m.y = r1;
    m.z = (Pair)r2;
    return Rows(m);
}

template <class A, class B>
static inline Matrix operator*(const A &a, const B &b)
{
    Matrix r;
    func_00441F70(&r, (const Matrix *)&a, (const Matrix *)&b);
    return r;
}

/* Turns the arc around its axis and pivot, then moves it to the tracked position. */
extern "C" void func_00354F18(Arc *self)
{
    Basis basis;
    basis.x = self->world.x;
    basis.y = self->world.y;
    basis.z = self->world.z;
    basis.w = unit;
    Matrix turn;
    func_00359E74(&turn, AxisAngle(self->axis, self->angle));
    self->world = turn * basis * Translation(Negate(self->pivot));
    self->world.w = WithW(Add(self->world.w, WithY(self->position, self->height)), 1.0f);
}
