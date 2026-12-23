/* matching device: use VU0 registers for matrix construction. */
#include "game/entity/NinjaChildEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

typedef simd::Octaword Name;
struct Matrix { u128 row[4]; Matrix(); };

extern "C" {
/* matching device: the joint table is used as a pointer here; its definition returns the address as an s32. */
Matrix *func_0023CE90(void *);
s32 func_0023C168(void *, const Name *);
}

extern "C" s128 func_0044BD3C(f32, f32, f32, f32);

static inline Matrix Scale(f32 scale)
{
    Matrix m;
    Vec v = (Vec)func_0044BD3C(scale, scale, scale, 0.0f);
    m.row[0] = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.row[1] = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.row[2] = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.row[3] = (u128)unit;
    return Matrix(m);
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace Y while preserving the other three lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

/* The first object supplies parameters and the second supplies the model owner. */
struct Skeleton;
struct Model { u8 pad[0xFC]; Skeleton *skeleton; };
struct Owner { Model *model; u8 pad[4]; void *effect; };
struct Part { u8 pad[4]; Owner *owner; };
struct Params {
    u8 pad[0x170];
    NinjaChildRange turn;
    u8 pad17C[0x10];
    NinjaChildRange fade;
    u8 pad198[0x2DF];
    u8 enabled;
};
struct Parent { u8 pad[4]; Params *params; };

extern "C" {
extern const Name D_0070CF80;
void func_0033A950(Owner *, u8);
void func_002465D0(void *);
void func_0033A9D8(Owner *);
void func_0023CF78(void *);
void func_00355BF0(void *, s128);
void func_0033A404(Owner *, Matrix *);
void func_0032E244(NinjaChildEntity *);
s128 func_0047DACC(s128, f32);
/* matching device: the owner is passed as a pointer; the definition takes it as an s32. */
void func_00285774(s32, s128, f32, NinjaChildEntity *, s32);
}

static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

extern "C" void NinjaChildEntity_preDraw(NinjaChildEntity *self)
{
    Params *params = ((Parent *)self->owner)->params;
    Owner *owner = ((Part *)self->model)->owner;
    if (!params->enabled) {
        func_0033A950(owner, 0);
#ifndef VERSION_SCPS_15096
        func_002465D0(((Part *)self->model)->owner->effect);
#endif
        return;
    }

    u8 visible = 1;
    if (!self->mode)
        visible = (bool)((self->warning + self->index) & 1);
    if (self->wait > 0)
        visible = 0;
    func_0033A950(owner, visible);
    func_0033A9D8(owner);

    Skeleton *skel = owner->model->skeleton;
    Matrix *base = func_0023CE90(skel);
    bool changed = false;
    for (s32 i = 0; i < 3; ++i) {
        if (i < self->lives)
            continue;
        Name name;
        name = D_0070CF80;
        ((char *)&name)[10] = '1' + i;
        s32 index = func_0023C168(skel, &name);
        if (index) {
            changed = true;
            base[index] = Scale(0.0f);
        }
    }
    if (changed)
        func_0023CF78(skel);

    {
        f32 v = params->turn.value;
        self->side.range.value = v;
        self->side.duration = 0;
        self->side.range.end = v;
        self->side.range.start = v;
        self->side.time = 0;
    }
    {
        f32 v = params->fade.value;
        self->bend.range.value = v;
        self->bend.duration = 0;
        self->bend.range.end = v;
        self->bend.range.start = v;
        self->bend.time = 0;
    }
    func_00355BF0(&self->path, 0);
    func_0033A404(owner, (Matrix *)self->transform);
    func_0032E244(self);
    *(s128 *)&self->position = SetY(*(s128 *)&self->path.value, self->height.value);
    Vec p = (Vec)func_0047DACC(*(s128 *)&self->path.value, self->height.value);
    Vec a = (Vec)SetY(*(s128 *)&self->path.value, self->height.value);
    Vec b = (Vec)SetY(*(s128 *)&self->velocity.value, self->velocityY.value);
    /* matching device: pack both vertical offsets without a scalar conversion. */
    self->target = Add(p, (Vec)m2c_ee_vec4_bits(0, 8, 0, 0));
    Vec target = Add(Add(a, b), (Vec)m2c_ee_vec4_bits(0, 9, 0, 0));
    func_00285774(4, (s128)target, 4.0f, self, self->index);
}
