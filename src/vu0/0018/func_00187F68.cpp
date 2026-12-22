/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix;
extern "C" {
void func_00441F40(Matrix *);
s128 func_0044C3C8(s128, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Matrix *func_00359E74(Matrix *, s128);
}

/* The rows are an array: separate X, Y, Z and position fields let the compiler move the loads ahead of the stores. */
struct Matrix {
    Vec row[4];
    Matrix() { func_00441F40(this); }
    Matrix(const Matrix &m) { *this = m; }
    Matrix &operator=(const Matrix &m)
    {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
        return *this;
    }
};

static inline Vec sum(Vec d)
{
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 dot(Vec a, Vec b)
{
    f32 result;
    /* matching device: extract the low word of the sum. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(sum(__builtin_mips5900_vmul(15, a, b, a))));
    return result;
}

static inline Vec normalized(Vec v)
{
    Vec d = sum(__builtin_mips5900_vmul(15, v, v, v));
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec up()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline s128 axisAngle(Vec axis, f32 angle)
{
    f32 half = angle * 0.5f;
    f32 sine = func_0036DA14(half);
    Vec scaled = __builtin_mips5900_vmulf(15, axis, sine, axis);
    /* matching device: keep the product in its own vector register before it moves to the argument. */
    asm("" : "=j"(scaled) : "0"(scaled));
    s128 xyz = (s128)scaled;
    return func_0044C3C8(xyz, func_0036DBF4(half));
}

static inline Matrix toMatrix(s128 rotation)
{
    Matrix m;
    return *func_00359E74(&m, rotation);
}

static inline Matrix rotation(Vec axis, f32 angle)
{
    Matrix m;
    m = toMatrix(axisAngle(axis, angle));
    return Matrix(m);
}

static inline Vec rotate(const Matrix &m, Vec v)
{
    Vec r = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, m.row[1], v, 2, r);
    return __builtin_mips5900_vmaddbc(15, r, m.row[2], v, 4, r);
}

/* Turns a direction toward another by the given angle and stops at the target. */
extern "C" Vec func_00187F68(const Vec &from, const Vec &to, f32 angle)
{
    f32 cosine = dot(from, to);
    if (func_0036DBF4(angle) < cosine)
        return to;
    // Opposite directions have no usable cross product, so turn around the Y axis.
    Vec axis;
    if (cosine < -0.95f)
        axis = up();
    else
        axis = normalized(cross(from, to));
    return rotate(rotation(axis, angle), from);
}
