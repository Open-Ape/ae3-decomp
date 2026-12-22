/* matching device: enable VU0 for the matrix and vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"
typedef float Vec __attribute__((vector_size(16)));

struct Name { u128 lo, hi; };
struct Matrix { u128 row[4]; };
struct Skeleton { u8 pad[0x80]; Matrix world; };
struct Model { u8 pad[0xFC]; Skeleton *skeleton; };
struct Owner { Model *model; };
struct Point { Vec pos; f32 radius; };
/* Layout inferred from the joint lookups and the position writes. */
struct State {
    u8 pad[4];
    Owner *owner;
    u8 pad8[0x7C];
    Point *first, *second;
    u8 pad8C[0x14];
    u128 firstOffset, secondOffset;
    f32 radius;
    u8 padC4[0x1C];
    Vec nearPos, farPos;
    bool disabled;
};

extern "C" {
extern const Name D_0070B080, D_0070B0A0, D_0070B0C0;
s32 func_00350970();
/* matching device: the joint table is used as a pointer here; its definition returns the address as an s32. */
Matrix *func_0023CE90(void *);
s32 func_0023C168(void *, const Name *);
}

static inline u128 Position(u128 v)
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

static inline Vec Transform(const Matrix &m, u128 point)
{
    Vec v = (Vec)point;
    Vec r = v;
    r = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], v, 1, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[2], v, 4, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[3], v, 8, r);
    return r;
}

static inline Vec Add(Vec a, Vec b)
{
    /* matching device: the sum reuses the second operand's register. */
    b = __builtin_mips5900_vadd(15, a, b, b);
    return b;
}

static inline Vec Scale(Vec a, f32 s)
{
    /* matching device: the result starts unset. */
    Vec o;
    o = __builtin_mips5900_vmulf(15, a, s, o);
    return o;
}

static inline Vec Lerp(Vec a, Vec b, f32 t)
{
    return Add(Scale(a, 1.0f - t), Scale(b, t));
}

extern "C" void func_00327DFC(State *self)
{
    Skeleton *skel = self->owner->model->skeleton;
    Matrix *joints = func_0023CE90(skel);
    Matrix world;
    Name name;
    world.row[0] = skel->world.row[0];
    world.row[1] = skel->world.row[1];
    world.row[2] = skel->world.row[2];
    world.row[3] = skel->world.row[3];

    name = D_0070B080;
    u128 a = Translation(joints, func_0023C168(skel, &name));
    if (!func_00350970())
        name = D_0070B0A0;
    else
        name = D_0070B0C0;
    u128 b = Translation(joints, func_0023C168(skel, &name));

    Vec p = Transform(world, a);
    p = Add((Vec)Position((u128)p), (Vec)self->firstOffset);
    Vec q = Transform(world, b);
    q = Add((Vec)Position((u128)q), (Vec)self->secondOffset);
    self->farPos = Lerp(p, q, 1.8f);
    self->nearPos = Lerp(p, q, 0.8f);

    /* matching device: pinned copies keep the two sums in vf5 and vf4 for the stores below. */
    register Vec startPoint asm("vf5");
    register Vec endPoint asm("vf4");
    startPoint = p;
    endPoint = q;
    if (!self->disabled) {
        /* matching device: an empty asm reads the pinned copies so that they are kept. */
        asm volatile("" : : "j"(startPoint), "j"(endPoint));
        Point *first = self->first;
        Point *second = self->second;
        first->radius = self->radius;
        first->pos = startPoint;
        second->radius = self->radius;
        second->pos = endPoint;
    }
}
