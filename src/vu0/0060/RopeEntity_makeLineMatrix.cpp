/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix { s128 row[4]; };
struct Position { s128 value; };

/* Layout inferred from the direction vector and the Z rotation. */
struct Joint {
    u8 pad0[0x170];
    f32 roll;
    u8 pad174[0x180 - 0x174];
    Position origin;
    u8 pad190[0x1F0 - 0x190];
    s128 end;
};

extern "C" {
f32 fastSin(f32);
f32 fastCos(f32);
f32 Vector_dot(s128, s128);
s128 simd_Vector_make(f32, f32, f32, f32);
f32 simd_getX(s128);
f32 simd_getY(s128);
f32 simd_getZ(s128);
s128 simd_withW(s128, f32);
s128 simd_multiplyQuaternions(s128, s128);
void Matrix_construct(Matrix *);
/* matching device: the vector arguments of the math helpers are declared as quadwords, which keeps them in general registers. */
Matrix *Matrix_fromQuaternion(Matrix *, s128);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
}

static inline s128 raw(Vec v) { return (s128)v; }
static inline Vec Scale(Vec v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }
static inline Vec Cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* matching device: like m2c_ee_vec4_bits, but packs the x and y lanes first. */
static inline s128 packLowFirst(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* The rotation that turns one direction into the other. */
static inline s128 Rotation(s128 from, s128 to)
{
    f32 dot = Vector_dot(from, to) + 1.0f;
    f32 s = __builtin_sqrtf(dot + dot);
    Vec axis = Scale(Cross((Vec)from, (Vec)to), 1.0f / s);
    return simd_withW((s128)axis, s * 0.5f);
}

static inline s128 AxisAngle(s128 axis, f32 angle)
{
    f32 half = angle * 0.5f;
    f32 s = fastSin(half);
    s128 scaled = raw(Scale((Vec)axis, s));
    return simd_withW(scaled, fastCos(half));
}

static inline s128 Euler(s128 angle)
{
    s128 axis = simd_Vector_make(1.0f, 0.0f, 0.0f, 0.0f);
    s128 x = AxisAngle(axis, simd_getX(angle));
    axis = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    s128 y = AxisAngle(axis, simd_getY(angle));
    axis = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    s128 z = AxisAngle(axis, simd_getZ(angle));
    return simd_multiplyQuaternions(simd_multiplyQuaternions(z, y), x);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}
static inline Matrix Translation(Position t, Matrix &m)
{
    Matrix_construct(&m);
    /* The two masked moves write all four lanes. */
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t.value, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 zero = 0;
    s128 last = m2c_ee_pcpyud(zero, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(last, zero);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.row[3] = (s128)w;
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    return Matrix(m);
}
static inline Matrix &RotationMatrix(s128 rotation, Matrix &m)
{
    Matrix_construct(&m);
    return *Matrix_fromQuaternion(&m, rotation);
}

static inline s128 Direction(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    s128 n = raw(Scale(v, inv));
    s128 zw = m2c_ee_ppacw_bits(1.0f, n);
    return m2c_ee_pcpyld(m2c_ee_prot3w(zw), n);
}

/* Makes the matrix that lies at the start of a rope and looks along it to its end; it turns places on the rope into
 * places in the world. */
extern "C" Matrix RopeEntity_makeLineMatrix(Joint *self)
{
    s128 forward = packLowFirst(0.0f, 0.0f, 1.0f, 0.0f);
    s128 direction = Direction(__builtin_mips5900_vsub(15, (Vec)self->end,
                                                        (Vec)self->origin.value, (Vec)self->origin.value));
    Matrix aim;
    Matrix scratch;
    aim = RotationMatrix(Rotation(forward, direction), scratch);
    Matrix place = Translation(self->origin, scratch);
    Matrix roll = RotationMatrix(Euler(packLowFirst(0.0f, 0.0f, self->roll, 0.0f)), scratch);
    Matrix_construct(&scratch);
    Matrix_multiply(&scratch, &place, &aim);
    return scratch * roll;
}
