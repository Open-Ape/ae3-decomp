#include "game/entity/MGSMMissileEntity.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Matrix { s128 x, y, z, pos; };
struct Effect { u8 pad[0x30]; s128 pos; };

extern "C" {
void Matrix_construct(Matrix *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void Matrix_fromQuaternion(Matrix *, s128);
f32 Vector_dot(s128, s128);
s128 simd_withW(s128, f32);
s128 simd_Vector_make(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
void Model_setMatrix(void *, const Matrix *);
s32 EffectHandle_isAlive(MGSMMissileHandle *);
Effect *EffectHandle_placement(MGSMMissileHandle *);
}

/* Shortest rotation that turns the Z axis into the given unit vector. */
static inline s128 fromZ(s128 to)
{
    Vec a;
    a = __builtin_mips5900_vsub(11, unit, unit, a);
    a = __builtin_mips5900_vaddbc(4, unit, unit, 8, a);
    f32 dot = Vector_dot((s128)a, to) + 1.0f;
    Vec cross = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, (Vec)to), (Vec)to, a);
    f32 length = __builtin_sqrtf(dot + dot);
    cross = __builtin_mips5900_vmulf(15, cross, 1.0f / length, cross);
    return simd_withW((s128)cross, length * 0.5f);
}

static inline Vec UnitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline void identity(Matrix &m)
{
    s128 zero = 0;
    s128 row = m2c_ee_pcpyud(zero, m2c_ee_prot3w((s128)unit));
    m.pos = row;
    row = m2c_ee_pcpyud(row, zero);
    m.y = row;
    row = m2c_ee_prot3w(row);
    m.x = row;
    m.z = m2c_ee_prot3w(row);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline Matrix rotationY(f32 angle)
{
    Matrix m;
    Matrix_construct(&m);
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = m2c_ee_vec4_bits(c, 0.0f, -s, 0.0f);
    s128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    s128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.pos = w;
    return Matrix(m);
}

static inline s128 raw(Vec v) { return (s128)v; }
static inline Vec scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

extern "C" void MGSMMissileEntity_preDraw(MGSMMissileEntity *self)
{
    MGSMMissileHandle *jet = &self->jet;
    Matrix m;
    Matrix_construct(&m);
    Matrix_fromQuaternion(&m, fromZ(self->direction));
    s128 position = self->current;
    self->position = position;
    m.pos = raw(add((Vec)position, scale((Vec)m.z, 5.0f)));
    Model_setMatrix(self->missileModel, &m);

    identity(m);
    m.pos = raw(add(self->ground, scale(UnitY(), 0.5f)));
    Model_setMatrix(self->markModel, &m);

    Matrix turned = m * rotationY(self->markAngle);
    f32 size = self->markScale;
    Vec x = scale((Vec)turned.x, size);
    Vec y = scale((Vec)turned.y, size);
    Vec z = scale((Vec)turned.z, size);
    m.pos = turned.pos;
    m.x = (s128)x;
    m.y = (s128)y;
    m.z = (s128)z;
    Model_setMatrix(self->turningMarkModel, &m);

    if (EffectHandle_isAlive(jet)) {
        Effect *effect = EffectHandle_placement(jet);
        s128 p = self->current;
        effect->pos = m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, p)), p);
    }
}
