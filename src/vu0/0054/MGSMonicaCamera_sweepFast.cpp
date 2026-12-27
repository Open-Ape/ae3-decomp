#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: change the lane view without a numeric conversion. */
static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

/* matching device: pack the low words of the scalar arguments before joining both pairs. */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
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

/* matching device: -mvu0-use-vf1-vf31 exposes the fixed VU basis in vf0. */
register v4sf vz asm("vf0");

typedef long long v2di __attribute__((vector_size(16)));

/* Inferred from the angle update and the vector read and write at +0x80 and +0x90. */
struct Obj {
    u8 pad0[0x80];
    u128 f80;
    u128 f90;
    u8 padA0[0x2C];
    f32 fCC;
    f32 fD0;
    u8 padD4[0x4];
    f32 fD8;
};

extern "C" {
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32);
f32 fastCos(f32);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
}

/* matching device: construct the product in its return slot. */
static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

/* matching device: pack row zero inline and use the scalar helper for the other rows. */
static inline void SetRotationY(Matrix &m, f32 a)
{
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = simd_Vector_make(s, 0.0f, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
}

/* matching device: use the VU accumulator for XYZ and clear W separately. */
static inline v4sf Cross(v4sf a, v4sf b)
{
    v4sf v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    v4sf z = vz;
    return __builtin_mips5900_vmulbc(8, z, z, 1, v);
}

static inline v4sf UnitY()
{
    /* matching device: reserve a VU destination. The two masks define XZW and Y
       before any component is read by the cross product. */
    v4sf v;
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(13, vz, vz, v);
    return __builtin_mips5900_vaddbc(2, vz, vz, 8, v);
}

/* matching device: reuse the length accumulator for the normalized result. */
static inline v4sf Normalize(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    v4sf unit = vz;
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* Turns a security camera from side to side at double speed while the guards are still on the lookout after an alert. */
extern "C" void MGSMonicaCamera_sweepFast(Obj *self)
{
    self->fD0 += self->fD8 + self->fD8;
    f32 limit = self->fCC;
    if (self->fD0 > limit)
        self->fD0 -= limit + limit;

    f32 angle = self->fD0;
    if (angle > limit * 0.5f)
        angle = limit - angle;
    else if (angle < -limit * 0.5f)
        angle = -limit - angle;

    Matrix rotation, basis;
    SetRotationY(rotation, angle * 0.017453291f);
    basis.r[2].q = self->f80;
    v4sf z = F(basis.r[2].q);
    v4sf x = Normalize(Cross(z, UnitY()));
    basis.r[0].q = Q(x);
    basis.r[1].q = Q(Cross(x, z));
    basis.r[3].q = Q(vz);
    basis = basis * rotation;

    /* matching device: interleave the third row with zero to clear its last lane. */
    u128 row = basis.r[2].q;
    v4si top;
    asm("ppacw %0,%1,%2" : "=r"(top) : "r"(0.0f), "r"(row));
    top = __builtin_mips5900_prot3w(top);
    self->f90 = (u128)__builtin_mips5900_pcpyld((v2di)top, (v2di)row);
}
