/* matching device: enable VU0 for the matrix and vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

struct Name { u128 lo, hi; };
struct Matrix { u128 row[4]; };
/* Layout inferred from the joint lookups and the two position writes. */
struct Skeleton { u8 pad[0x80]; Matrix world; };
struct Model { u8 pad[0xFC]; Skeleton *skeleton; };
struct Owner { Model *model; };
struct Point { u128 pos; f32 radius; };

extern "C" {
Matrix *func_0023CE90(void *);
s32 func_0023C168(void *, const Name *);
}

static inline Vec Transform(const Matrix &m, Vec v)
{
    Vec r = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[2], v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[3], v, 8, r);
}

static inline u128 Position(Vec v)
{
    /* matching device: pack Z with 1.0f and retain both low lanes. */
    s128 hi = m2c_ee_ppacw_bits(1.0f, (s128)v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(hi), (s128)v);
}

static inline u128 Translation(const Matrix *joints, s32 index)
{
    /* matching device: keep the 32-bit joint base first in the address sum. */
    return ((const Matrix *)((u32)joints + ((u32)index << 6)))->row[3];
}

struct State {
    u8 pad[4];
    Owner *owner;
    u8 pad8[0x78];
    Point *first, *second;
};

extern "C" {
extern const Name D_0070CC10, D_0070CC30;
}

extern "C" void func_0032D2B8(State *self)
{
    Skeleton *skel = self->owner->model->skeleton;
    Matrix *joints = func_0023CE90(skel);
    Matrix world;
    Name name;
    world.row[0] = skel->world.row[0];
    world.row[1] = skel->world.row[1];
    world.row[2] = skel->world.row[2];
    world.row[3] = skel->world.row[3];
    name = D_0070CC10;
    u128 a = Translation(joints, func_0023C168(skel, &name));
    name = D_0070CC30;
    u128 b = Translation(joints, func_0023C168(skel, &name));
    Point *first = self->first;
    first->pos = Position(Transform(world, (Vec)a));
    first->radius = 9.0f;
    Point *second = self->second;
    second->pos = Position(Transform(world, (Vec)b));
    second->radius = 9.0f;
}
