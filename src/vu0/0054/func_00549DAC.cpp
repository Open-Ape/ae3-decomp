#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Matrix { s128 x, y, z, pos; };
struct Handle { u16 id, generation; };
struct Model;
struct Effect { u8 pad[0x30]; s128 pos; };

/* Inferred from the constructor, the destructor and this update. */
struct Missile {
    u8 pad0[0x30];
    s128 origin;
    u8 pad40[0x20];
    s128 previous, position, direction;
    u8 pad90[0x10];
    s128 target, ground;
    Model *muzzle, *body, *trail;
    Handle jet;
    s32 owner;
    f32 timer, life;
    s16 state;
    u16 flags;
    f32 speed, warmup, angle;
    s32 sound;
};

extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00359E74(Matrix *, s128);
f32 func_004748AC(s128, s128);
s128 func_0044C3C8(s128, f32);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void func_00267F8C(Model *, const Matrix *);
s32 func_001651E4(Handle *);
Effect *func_001652A8(Handle *);
}

/* Shortest rotation that turns the Z axis into the given unit vector. */
static inline s128 fromZ(s128 to)
{
    Vec a;
    a = __builtin_mips5900_vsub(11, unit, unit, a);
    a = __builtin_mips5900_vaddbc(4, unit, unit, 8, a);
    f32 dot = func_004748AC((s128)a, to) + 1.0f;
    Vec cross = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, (Vec)to), (Vec)to, a);
    f32 length = __builtin_sqrtf(dot + dot);
    cross = __builtin_mips5900_vmulf(15, cross, 1.0f / length, cross);
    return func_0044C3C8((s128)cross, length * 0.5f);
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
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix rotationY(f32 angle)
{
    Matrix m;
    func_00441F40(&m);
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 x = m2c_ee_vec4_bits(c, 0.0f, -s, 0.0f);
    s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.pos = w;
    return Matrix(m);
}

static inline s128 raw(Vec v) { return (s128)v; }
static inline Vec scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

extern "C" void func_00549DAC(Missile *self)
{
    Handle *jet = &self->jet;
    Matrix m;
    func_00441F40(&m);
    func_00359E74(&m, fromZ(self->direction));
    s128 position = self->position;
    self->origin = position;
    m.pos = raw(add((Vec)position, scale((Vec)m.z, 5.0f)));
    func_00267F8C(self->muzzle, &m);

    identity(m);
    m.pos = raw(add((Vec)self->ground, scale(UnitY(), 0.5f)));
    func_00267F8C(self->body, &m);

    Matrix turned = m * rotationY(self->angle);
    f32 size = self->warmup;
    Vec x = scale((Vec)turned.x, size);
    Vec y = scale((Vec)turned.y, size);
    Vec z = scale((Vec)turned.z, size);
    m.pos = turned.pos;
    m.x = (s128)x;
    m.y = (s128)y;
    m.z = (s128)z;
    func_00267F8C(self->trail, &m);

    if (func_001651E4(jet)) {
        Effect *effect = func_001652A8(jet);
        s128 p = self->position;
        effect->pos = m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, p)), p);
    }
}
