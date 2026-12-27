#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: vf0 supplies the constant w component. */
register Vec unit asm("vf0");

static inline u128 Q(Vec a) { return (u128)a; }
static inline u128 Q(Words a) { return (u128)a; }
static inline Vec F(u128 a) { return (Vec)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    Words xy;
    u128 zw;
    /* matching device: pack both pairs of float lanes. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((Words)zw, xy));
}

static inline Vec SetY(Vec v, f32 y)
{
    u128 q = Q(v), lo;
    /* matching device: insert the scalar into y while preserving x. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(q));
    return (Vec)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pair)q, (Pair)q), (Pair)lo);
}

static inline Vec Normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 scale = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, scale, v);
}

static inline f32 Trunc(f32 x)
{
    f32 r;
    /* matching device: truncate entirely in floating point registers. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

static inline f32 Abs(f32 x)
{
    /* matching device: take the absolute value in one floating point instruction. */
    asm("abs.s %0,%1" : "=f"(x) : "f"(x));
    return x;
}

static inline f32 Mod(f32 x, f32 y) { return x - Trunc(x / y) * y; }

static inline f32 WrapAngle(f32 a)
{
    if (a < 0.0f)
        return Mod(a - 3.1415927f, 6.2831855f) + 3.1415927f;
    return Mod(a + 3.1415927f, 6.2831855f) - 3.1415927f;
}

static inline f32 Min(f32 a, f32 b)
{
    /* matching device: issue the minimum after its bound is loaded. */
    asm("min.s %0,%1,%2" : "=f"(a) : "f"(a), "f"(b));
    return a;
}

static inline f32 Max(f32 a, f32 b)
{
    /* matching device: issue the maximum after its bound is loaded. */
    asm("max.s %0,%1,%2" : "=f"(a) : "f"(a), "f"(b));
    return a;
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

extern "C" {
u128 simd_Vector_make(f32, f32, f32, f32);
f32 angleOfDirection(u128);
f32 fastSin(f32);
f32 fastCos(f32);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
}

static inline Matrix Identity()
{
    Matrix m;
    Pair zero = (Pair)(u128)0;
    u128 r3 = (u128)__builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    u128 r1 = (u128)__builtin_mips5900_pcpyud((Pair)r3, zero);
    u128 r0 = Q(__builtin_mips5900_prot3w((Words)r1));
    u128 r2 = Q(__builtin_mips5900_prot3w((Words)r0));
    m.r[3].q = r3;
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    return Matrix(m);
}

static inline Matrix RotX(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f), r1 = simd_Vector_make(0.0f, c, s, 0.0f),
         r2 = simd_Vector_make(0.0f, -s, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = simd_Vector_make(s, 0.0f, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

struct Turn {
    Matrix upper, lower;
    bool active, settled;
    f32 angle;
};

/* Eases a turn towards the target and derives the two rotations that carry it. */
extern "C" void MonkeyLookTurn_update(Turn *self, Vec position, u128 facing, Vec target)
{
    if (self->active) {
        Vec direction = Normalize(SetY(__builtin_mips5900_vsub(15, target, position, position), 0.0f));
        f32 yaw = angleOfDirection(Q(direction));
        f32 turn = WrapAngle(yaw - angleOfDirection(facing));
        f32 goal = Min(Max(turn, -2.1991148f), 2.1991148f);
        self->angle += (goal - self->angle) * 0.1f;
        self->settled = Abs(goal - self->angle) < 0.01f;
    } else {
        if (Abs(self->angle) < 0.01f)
            self->angle = 0.0f;
        else
            self->angle -= self->angle * 0.1f;
        self->settled = false;
    }

    if (self->angle != 0.0f) {
        Matrix yaw = RotY(self->angle * 0.5f);
        self->upper = RotX(Abs(self->angle) * 0.1f) * yaw;
        self->lower = RotX(Abs(self->angle) * -0.2f) * yaw;
    } else {
        Matrix identity = Identity();
        self->lower = identity;
        self->upper = identity;
    }
}
