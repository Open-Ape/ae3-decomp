/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix { s128 row[4]; };
struct Pose { s128 position, rotation, scale; Matrix matrix; };
struct Model;
/* Names are inferred: this places the three models of the cannon and finds the point of its muzzle. */
struct Self {
    u8 pad0[0xC8];
    f32 scale;
    u8 padCC[0x2F0 - 0xCC];
    bool level;
    u8 pad2F1[0x310 - 0x2F1];
    Pose base, body;
    u8 pad3F0[0x468 - 0x3F0];
    f32 pitch;
    u8 pad46C[4];
    s128 muzzle;
    u8 pad480[0x9E4 - 0x480];
    Model *baseModel, *bodyModel, *barrelModel;
};

extern "C" {
f32 fastSin(f32);
f32 fastCos(f32);
f32 Vector_dot(s128, s128);
s128 simd_withW(s128, f32);
void Matrix_construct(Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
void drawDebugSphere(s128, s128, f32);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void EntityTransform_construct(Pose *);
Matrix *EntityTransform_makeUnscaledMatrix(Pose *);
Matrix *EntityTransform_makeMatrix(Pose *);
s32 Model_setMatrix(Model *, const Matrix *);
}

static inline s128 raw(Vec v) { return (s128)v; }
static inline Vec Scale(Vec v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }
static inline Vec Cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}
static inline Vec Transform(const Matrix &m, Vec v)
{
    Vec acc = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], v, 1, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, (Vec)m.row[1], v, 2, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, (Vec)m.row[2], v, 4, v);
    return __builtin_mips5900_vmaddbc(15, acc, (Vec)m.row[3], v, 8, v);
}

/* matching device: like m2c_ee_vec4_bits, but packs the x and y lanes first. */
static inline s128 packLowFirst(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}
static inline s128 Color(f32 r, f32 g, f32 b) { return packLowFirst(r, g, b, 1.0f); }

/* The rotation that turns one direction into the other. */
static inline s128 Rotation(s128 from, s128 to)
{
    f32 dot = Vector_dot(from, to) + 1.0f;
    f32 s = __builtin_sqrtf(dot + dot);
    Vec axis = Scale(Cross((Vec)from, (Vec)to), 1.0f / s);
    return simd_withW((s128)axis, s * 0.5f);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}
static inline Matrix Translation(s128 t)
{
    Matrix m;
    Matrix_construct(&m);
    /* The two masked moves write all four lanes. */
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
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
static inline Matrix RotationMatrix(s128 rotation)
{
    Matrix m;
    Matrix_construct(&m);
    return *Matrix_fromQuaternion(&m, rotation);
}

static inline Matrix Pitch(const f32 &pitch)
{
    s128 forward = packLowFirst(0.0f, 0.0f, 1.0f, 1.0f);
    f32 y = fastSin(pitch);
    f32 z = fastCos(pitch);
    return RotationMatrix(Rotation(forward, packLowFirst(0.0f, y, z, 1.0f)));
}

/* Moves the three models of the cannon to its present aim and works out the point from which the ball starts. */
extern "C" void CannonEntity_placeModels(Self *self)
{
    Matrix base, body, barrel;
    Matrix_construct(&base);
    Matrix_construct(&body);
    Matrix_construct(&barrel);
    {
        Pose pose = self->base;
        f32 scale = self->scale;
        pose.scale = packLowFirst(scale, scale, scale, 1.0f);
        base = *EntityTransform_makeMatrix(&pose);
        Model_setMatrix(self->baseModel, EntityTransform_makeMatrix(&pose));
        EntityTransform_construct(&pose);
        body = pose.matrix = base * *EntityTransform_makeUnscaledMatrix(&self->body);
        Model_setMatrix(self->bodyModel, &body);
    }
    barrel = body * Translation(m2c_ee_vec4_bits(0.0f, 54.0f, 0.0f, 1.0f)) * Pitch(self->pitch);
    Model_setMatrix(self->barrelModel, &barrel);
    Vec offset;
    if (self->level)
        offset = (Vec)packLowFirst(0.0f, 0.0f, 80.0f, 1.0f);
    else
        offset = (Vec)packLowFirst(0.0f, 45.0f, 80.0f, 1.0f);
    *(Vec *)&self->muzzle = Transform(barrel, offset);
    drawDebugSphere(self->muzzle, Color(0.0f, 1.0f, 0.0f), 10.0f);
}
