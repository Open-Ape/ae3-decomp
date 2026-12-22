/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the VU0 builtins. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* matching device: read the constant VU0 vector for the reciprocal square root. */
register v4sf vz asm("vf0");

struct Matrix {
    v4sf r[4];
    Matrix();
    Matrix(const Matrix &m) { r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3]; }
};

extern "C" {
void func_00441F40(Matrix *) throw();
u128 func_0044C3C8(u128, f32) throw(); /* the vector with another w */
Matrix *func_00359E74(Matrix *, u128) throw(); /* the matrix of a quaternion */
u128 func_0035A8D0(const u128 *, const u128 *, f32) throw(); /* blends two quaternions */
v4sf func_0010694C(u128 from, u128 to, f32 t);
}

inline Matrix::Matrix() { func_00441F40(this); }

static inline Matrix QuatMatrix(u128 q)
{
    Matrix m;
    return Matrix(*func_00359E74(&m, q));
}

static inline v4sf Cross(v4sf a, v4sf b)
{
    v4sf acc = __builtin_mips5900_vopmula(a, b);
    return __builtin_mips5900_vopmsub(acc, b, a);
}

static inline v4sf operator*(const Matrix &m, v4sf p)
{
    v4sf t = p;
    t = __builtin_mips5900_vmulbc(15, m.r[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[2], p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m.r[3], p, 8, t);
}

/* The dot product of two directions in lane x. */
static inline v4sf Dot(v4sf a, v4sf b)
{
    v4sf d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline v4sf Normalized(v4sf v)
{
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, Dot(v, v), 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

/* matching device: move the low word of a quadword to a float register. */
static inline f32 GetX(v4sf v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* The quaternion that turns one unit direction into another. */
static inline u128 Arc(v4sf from, v4sf to)
{
    f32 s = GetX(Dot(from, to)) + 1.0f;
    s = __builtin_sqrtf(s + s);
    v4sf axis = Cross(from, to);
    axis = __builtin_mips5900_vmulf(15, axis, 1.0f / s, axis);
    return func_0044C3C8((u128)axis, s * 0.5f);
}

/* Turns a direction part of the way toward a second direction. The result has unit length. */
v4sf func_0010694C(u128 from, u128 to, f32 t)
{
    u128 full = Arc((v4sf)from, (v4sf)to);
    u128 none = Arc((v4sf)from, (v4sf)from);
    Matrix m = QuatMatrix(func_0035A8D0(&none, &full, t));
    return Normalized(m * (v4sf)from);
}
