/* matching device: use VU0 registers for matrix construction. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
union Quad { s128 q; Words w; };
struct Name { Words lo, hi; Name() {} };
struct Matrix { u128 row[4]; Matrix(); };

extern "C" {
/* matching device: address results and arguments are declared as pointers here. */
Matrix *func_0023CE90(void *);
s32 func_0023C168(void *, const Name *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    func_00441F70(&m, &a, &b);
    return m;
}

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
}

static inline Matrix RotateY(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    /* matching device: pack the first row before the three out-of-line calls. */
    s128 x = m2c_ee_vec4_bits(c, 0.0f, -s, 0.0f);
    s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return Matrix(m);
}

static inline Matrix Scale(s128 factors)
{
    Matrix m;
    Vec v = (Vec)factors;
    m.row[0] = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.row[1] = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.row[2] = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.row[3] = (u128)unit;
    return Matrix(m);
}

/* The owner leads to the skeleton, and the actor has a world matrix at 0x690. */
struct Model { u8 pad[0xFC]; void *skeleton; };
struct Owner { Model *model; };
struct Actor { u8 pad[0x690]; Matrix world; };
extern "C" {
void func_00344644(Actor *, Owner *, s32);
Matrix *func_0023CDB4(void *);
void func_0023CF80(void *);
}

struct State {
    u8 pad[4];
    Owner *owner;
    u8 pad8[0x64];
    Actor *actor;
    u8 pad70[0x10];
    u128 position;
    f32 angle;
    u8 pad94[8];
    f32 scale;
    u128 axis;
    Vec size;
};

/* The constant name is read as plain data. */
struct NameData { Words lo, hi; };
extern "C" const NameData D_0070E480;

extern "C" void func_00333F84(State *self)
{
    /* matching device: keep one live across the joint lookups. */
    register f32 one asm("$f23") = 1.0f;
    Actor *actor = self->actor;
    func_00344644(actor, self->owner, 8);
    void *skel = self->owner->model->skeleton;
    /* matching device: hold the two halves of the name in fixed registers. */
    register Words lo asm("t7") = D_0070E480.lo;
    register Words hi asm("t5") = D_0070E480.hi;
    /* matching device: the argument is set before the name is stored. */
    register void *skeleton asm("a0") = skel;
    Name name;
    asm("" : "=m"(name) : "r"(skeleton));
    name.lo = lo;
    name.hi = hi;
    Matrix *joints = func_0023CDB4(skeleton);
    s32 index = func_0023C168(skel, &name);

    /* matching device: pack the non-uniform scale in one register. */
    Vec factors = (Vec)m2c_ee_vec4_bits(0.7f, one, one, 0.0f);
    s128 scale = (s128)__builtin_mips5900_vmulf(15, factors, self->scale, factors);
    Matrix result = RotateY(-self->angle) * Scale(scale);
    /* matching device: keep the 32-bit base first in both joint address sums. */
    Matrix *joint = (Matrix *)((u32)joints + ((u32)index << 6));
    result.row[3] = joint->row[3];
    *joint = result;
    func_0023CF80(skel);

    Matrix world = actor->world;
    Matrix *base = func_0023CE90(skel);
    Matrix transformed = world * *(Matrix *)((u32)base + ((u32)index << 6));
    self->position = transformed.row[3];
    self->axis = transformed.row[0];
    /* matching device: keep the second size in packed lanes. */
    Vec size = (Vec)m2c_ee_vec4_bits(1.0f, 1.95f, 1.0f, 0.0f);
    self->size = __builtin_mips5900_vmulf(15, size, self->scale, size);
}
