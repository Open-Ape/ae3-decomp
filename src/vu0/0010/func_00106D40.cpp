/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the VU0 builtins. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* matching device: read the constant VU0 vector for the reciprocal square root. */
register v4sf vz asm("vf0");

struct Matrix {
    v4sf r[4];
    Matrix();
    Matrix(const Matrix &m) { r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3]; }
    Matrix &operator=(const Matrix &m)
    {
        r[0] = m.r[0];
        r[1] = m.r[1];
        r[2] = m.r[2];
        r[3] = m.r[3];
        return *this;
    }
};

extern "C" {
void func_00441F40(Matrix *) throw();
f32 func_0036DA14(f32) throw();        /* sine */
f32 func_0036DBF4(f32) throw();        /* cosine */
u128 func_0044C3C8(u128, f32) throw(); /* the vector with another w */
Matrix *func_00359E74(Matrix *, u128) throw(); /* the matrix of a quaternion */
v4sf func_00106D40(u128 from, u128 to, f32 angle);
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

static inline s64 Equal(u128 a, u128 b)
{
    v4si lanes = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi packed = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)lanes);
    __int128_t wide = (__int128_t)packed;
    u64 bits = wide;
    u64 differ;
    /* matching device: invert the packed lane flags without folding them into the test. */
    __asm__("nor %0,$0,%1" : "=r"(differ) : "r"(bits));
    s64 same = 0;
    if (differ == 0) {
        same = 1;
        /* matching device: the unused store keeps the test as a separate flag. */
        bits = 0;
    }
    return same;
}

/* The rotation about an axis, through a quaternion. */
static inline Matrix AxisAngle(v4sf axis, f32 angle)
{
    Matrix m;
    f32 half = angle * 0.5f;
    v4sf v = __builtin_mips5900_vmulf(15, axis, func_0036DA14(half), axis);
    u128 q = func_0044C3C8((u128)v, func_0036DBF4(half));
    m = QuatMatrix(q);
    return Matrix(m);
}

/* Turns a direction by an angle toward a second direction. The result has unit length. */
v4sf func_00106D40(u128 from, u128 to, f32 angle)
{
    if (Equal(from, to)) {
        return (v4sf)from;
    }
    Matrix m = AxisAngle(Cross((v4sf)from, (v4sf)to), angle);
    return Normalized(m * (v4sf)from);
}
