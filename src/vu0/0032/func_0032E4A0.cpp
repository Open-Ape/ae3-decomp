/* matching device: use VU0 registers for matrix construction. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

struct Name { u128 lo, hi; };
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
typedef f32 (*Curve)(f32);
/* A blended value and its end points; the parameters and the state share this type. */
struct Range { f32 value, start, end; };
struct Blend { f32 time, duration; Curve curve; f32 unkC; Range r; };
struct Params {
    u8 pad[0x170];
    Range turn;
    u8 pad17C[0x10];
    Range fade;
    u8 pad198[0x2DF];
    u8 enabled;
};
struct Parent { u8 pad[4]; Params *params; };
struct Motion {
    u8 pad[0x10];
    s128 pos;
    u8 pad20[0x2C];
    f32 height;
};
struct State {
    u8 pad[0x30];
    s128 pos;
    u8 pad40[0x18];
    Parent *parent;
    Part *part;
    Motion main;
    u8 padB0[0x100];
    Blend turn, fade;
    u8 pad1E8[0x68];
    Motion other;
    u8 pad2A0[0x30];
    Matrix world;
    u8 pad310[0x44];
    s32 active, index, unknown, timer, phase;
    u8 pad368[8];
    s32 count;
    u8 pad374[0xC];
    Vec target;
};

extern "C" {
extern const Name D_0070CF80;
void func_0033A950(Owner *, u8);
void func_002465D0(void *);
void func_0033A9D8(Owner *);
void func_0023CF78(void *);
void func_00355BF0(void *, s128);
void func_0033A404(Owner *, Matrix *);
void func_0032E244(State *);
s128 func_0047DACC(s128, f32);
/* matching device: the owner is passed as a pointer; the definition takes it as an s32. */
void func_00285774(s32, s128, f32, State *, s32);
}

static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

extern "C" void func_0032E4A0(State *self)
{
    Params *params = self->parent->params;
    Owner *owner = self->part->owner;
    if (!params->enabled) {
        func_0033A950(owner, 0);
#ifndef VERSION_SCPS_15096
        func_002465D0(self->part->owner->effect);
#endif
        return;
    }

    u8 visible = 1;
    if (!self->active)
        visible = (bool)((self->phase + self->index) & 1);
    if (self->timer > 0)
        visible = 0;
    func_0033A950(owner, visible);
    func_0033A9D8(owner);

    Skeleton *skel = owner->model->skeleton;
    Matrix *base = func_0023CE90(skel);
    bool changed = false;
    for (s32 i = 0; i < 3; ++i) {
        if (i < self->count)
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
        self->turn.r.value = v;
        self->turn.duration = 0;
        self->turn.r.end = v;
        self->turn.r.start = v;
        self->turn.time = 0;
    }
    {
        f32 v = params->fade.value;
        self->fade.r.value = v;
        self->fade.duration = 0;
        self->fade.r.end = v;
        self->fade.r.start = v;
        self->fade.time = 0;
    }
    func_00355BF0(&self->main, 0);
    func_0033A404(owner, &self->world);
    func_0032E244(self);
    self->pos = SetY(self->main.pos, self->main.height);
    Vec p = (Vec)func_0047DACC(self->main.pos, self->main.height);
    Vec a = (Vec)SetY(self->main.pos, self->main.height);
    Vec b = (Vec)SetY(self->other.pos, self->other.height);
    /* matching device: pack both vertical offsets without a scalar conversion. */
    self->target = Add(p, (Vec)m2c_ee_vec4_bits(0, 8, 0, 0));
    Vec target = Add(Add(a, b), (Vec)m2c_ee_vec4_bits(0, 9, 0, 0));
    func_00285774(4, (s128)target, 4.0f, self, self->index);
}
