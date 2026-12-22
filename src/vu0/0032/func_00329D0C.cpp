/* matching device: enable VU0 for the matrix and vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

struct Name { Vec lo, hi; };
struct Matrix { u128 row[4]; };
/* Layout inferred from the joint lookups and the two position writes. */
struct Skeleton { u8 pad[0x80]; Matrix world; };
struct Model { u8 pad[0xFC]; Skeleton *skeleton; };
struct Owner { Model *model; };
struct Point { Vec pos; f32 radius; };

extern "C" {
/* matching device: the joint table is used as a pointer here; its definition returns the address as an s32. */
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
    Model *other;
    u8 pad84[0x30];
    Point *first, *second;
};

extern "C" const Name D_0070C590;

static inline u128 Locate(Model *model, const Name &name)
{
    Skeleton *skel = model->skeleton;
    Matrix *joints = func_0023CE90(skel);
    Matrix world;
    world.row[0] = skel->world.row[0];
    world.row[1] = skel->world.row[1];
    world.row[2] = skel->world.row[2];
    world.row[3] = skel->world.row[3];
    u128 joint = Translation(joints, func_0023C168(skel, &name));
    return Position(Transform(world, (Vec)joint));
}

extern "C" void func_00329D0C(State *self)
{
    Name name = D_0070C590;
    u128 a = Locate(self->owner->model, name);
    u128 b = Locate(self->other, name);
    /* matching device: the second endpoint is loaded first. */
    Point *second = self->second;
    Point *first = self->first;
    first->pos = (Vec)a;
    first->radius = 10.0f;
    second->pos = (Vec)b;
    second->radius = 10.0f;
}
