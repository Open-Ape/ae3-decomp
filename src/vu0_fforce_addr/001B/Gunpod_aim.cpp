#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 for target projections, -fforce-addr for the pitch store. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: form the two pairs in integer registers before the final vector pack. */
static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

struct Matrix {
    u128 row[4];
    Matrix();
};

extern "C" {
s128 simd_Vector_make(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
Matrix *Puppet_getLocalMatrices(void *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix result;
    Matrix_multiply(&result, &a, &b);
    return result;
}

static inline void SetRows(Matrix &m, u128 x, u128 y, u128 z, u128 pos)
{
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = pos;
}

static inline Matrix RotY(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = Pack(c, 0.0f, -s, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 pos = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    SetRows(m, x, y, z, pos);
    return Matrix(m);
}

static inline Matrix RotX(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = Pack(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = simd_Vector_make(0.0f, c, s, 0.0f);
    u128 z = simd_Vector_make(0.0f, -s, c, 0.0f);
    u128 pos = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    SetRows(m, x, y, z, pos);
    return Matrix(m);
}

/* matching device: vf0 supplies the homogeneous row. */
register Vec unit asm("vf0");

namespace {
/* Layout inferred from the two joint indices, rotation axes and target query. */
struct Model { u8 pad[0x40]; s128 position; };
struct Gun {
    u8 pad[0x10];
    Model *model;
    u8 pad14[0x3C4];
    void *target;
    u8 pad3DC[4];
    s32 pivot, barrel;
    f32 yaw, pitch;
};
}

extern "C" {
extern f32 game_pictureTime;
void Puppet_onLocalMatricesChanged(Model *);
Matrix *Puppet_getNodeMatrices(Model *);
Matrix *Puppet_getMatrix(Model *);
Matrix *Matrix_invert(Matrix *, const Matrix *);
s128 entity_getNearestTargetPoint(void *, s128);
}

static inline Matrix Inverse(const Matrix &m)
{
    Matrix temp;
    return *Matrix_invert(&temp, &m);
}

static inline Vec Transform(const Matrix &m, Vec p)
{
    Vec a = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], p, 1, p);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.row[1], p, 2, p);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.row[2], p, 4, p);
    return __builtin_mips5900_vmaddbc(15, a, (Vec)m.row[3], unit, 8, p);
}

typedef long long Pair __attribute__((vector_size(16)));

static inline Vec Project(Vec v, bool vertical)
{
    Words lo;
    /* matching device: interleave zero then rotate for the vertical plane. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(0.0f), "r"(v));
    if (vertical)
        lo = __builtin_mips5900_prot3w(lo);
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline f32 Dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 value;
    /* matching device: read the dot product from the low word. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(d));
    return value;
}

static inline Vec Normalize(Vec in)
{
    /* matching device: retain the packed input on the short-vector path. */
    u128 raw = (u128)in;
    Words p = (Words)raw;
    f32 length = __builtin_sqrtf(Dot((Vec)p, (Vec)p));
    if (length > 1e-10f) {
        Vec out = __builtin_mips5900_vmulf(15, (Vec)p, 1.0f / length, (Vec)p);
        raw = (u128)out;
    }
    return (Vec)raw;
}

/* Applies the current gun angles and, unless tracking is disabled, adjusts them toward the target by one radian per
 * second within the yaw and pitch limits. */
extern "C" void Gunpod_aim(Gun *self, u8 skipAim)
{
    Matrix *base = Puppet_getLocalMatrices(self->model);
    /* matching device: keep the address of the yaw store across the joint updates. */
    f32 *yaw = &self->yaw;
    /* matching device: add the joint offsets before the base address for the two reads. */
    Matrix *pivot = (Matrix *)(((u32)self->pivot << 6) + (u32)base);
    *pivot = *pivot * RotY(self->yaw);
    Matrix rot = *(Matrix *)(((u32)self->barrel << 6) + (u32)base);
    rot.row[3] = (u128)unit;
    rot = RotX(self->pitch) * rot;
    Matrix *barrel = base + self->barrel;
    rot.row[3] = barrel->row[3];
    *barrel = rot;
    Puppet_onLocalMatricesChanged(self->model);
    if (skipAim)
        return;

    Matrix inv;
    Matrix *world = Puppet_getMatrix(self->model);
    Matrix *bones = Puppet_getNodeMatrices(self->model);
    inv = Inverse(*world * bones[self->pivot]);
    Vec aim = Transform(inv, (Vec)entity_getNearestTargetPoint(self->target, self->model->position));
    Vec flat = Normalize(Project(aim, false));
    /* matching device: write YZW, then fill the unused X lane in the same VU register. */
    Vec right;
    right = __builtin_mips5900_vsub(14, unit, unit, right);
    right = __builtin_mips5900_vaddbc(1, unit, unit, 8, right);
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    Vec left = __builtin_mips5900_vsub(15, zero, right, zero);
    f32 yawDot = Dot(flat, left);
    if (__builtin_fabsf(yawDot) > 0.1f) {
        f32 step = game_pictureTime;
        f32 a = self->yaw;
        *yaw = yawDot < 0.0f ? a - step : a + step;
        if (self->yaw < -1.5707964f)
            self->yaw = -1.5707964f;
        if (self->yaw > 1.5707964f)
            self->yaw = 1.5707964f;
    }

    Matrix *world2 = Puppet_getMatrix(self->model);
    Matrix *bones2 = Puppet_getNodeMatrices(self->model);
    inv = Inverse(*world2 * bones2[self->barrel]);
    aim = Transform(inv, (Vec)entity_getNearestTargetPoint(self->target, self->model->position));
    Vec vertical = Normalize(Project(aim, true));
    /* matching device: write XZW, then fill the unused Y lane in the same VU register. */
    Vec up;
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
    f32 pitchDot = Dot(vertical, up);
    if (__builtin_fabsf(pitchDot) > 0.1f) {
        f32 step = game_pictureTime;
        f32 a = self->pitch;
        self->pitch = pitchDot < 0.0f ? a - step : a + step;
        if (self->pitch < -0.7853982f)
            self->pitch = -0.7853982f;
        if (self->pitch > 0.7853982f)
            self->pitch = 0.7853982f;
    }
}
