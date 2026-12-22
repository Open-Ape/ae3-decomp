#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));

struct Name { s128 lo, hi; };
/* Inferred from the shared setters called on self + 0x60. */
struct Body {
    Vec pos, dir, from, to;
    u8 pad40[0x1E4];
    f32 blend, blendOffset;
    u8 pad22C[8];
    f32 flash, stun;
    u8 pad23C[0x3C];
    s32 stage, health, flags, options, state;
    u8 pad28C[0x14];
    u8 shake[0x10];
};
struct Obj {
    u8 pad0[0x60];
    Body body;
    u8 pad310[0x30];
    u8 matrix[0x40];
};
typedef void (*Update)(Body *);

extern "C" {
extern f32 D_00635488;
extern const Update D_00693A80[];
extern Name D_006FB4B0;
void func_002C691C(Body *);
void func_002C5FBC(Body *, const Name *);
void func_002CA064(Body *);
void func_002C76C0(Body *, void *);
void func_002C6DA0(Body *);
void func_002C705C(Body *);
void func_002C73F8(Body *);
void func_002C68B4(Body *);
void func_002464D0(void *);
}

static inline s128 setW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

static inline Vec blend(Vec a, Vec b, f32 t)
{
    Vec x = __builtin_mips5900_vmulf(15, a, 1.0f - t, a);
    Vec y = __builtin_mips5900_vmulf(15, b, t, b);
    return __builtin_mips5900_vadd(15, x, y, x);
}

extern "C" void func_0054959C(Obj *self)
{
    Body *body = &self->body;
    if (self->body.flash > 0.0f)
        self->body.flash -= D_00635488;
    if (self->body.stun > 0.0f)
        self->body.stun -= D_00635488;
    self->body.options = 0;
    func_002C691C(body);
    s32 stage = 3 - (self->body.health - 1) / 330;
    self->body.stage = stage;
    if (stage >= 4)
        self->body.stage = 3;
    else if (stage < 0)
        self->body.stage = 0;
    D_00693A80[self->body.state](body);
    Vec point = blend(body->from, body->to, (body->blend + body->blendOffset) * 0.01f);
    body->pos = (Vec)setW((s128)point, 1.0f);
    Name name = D_006FB4B0;
    func_002C5FBC(body, &name);
    func_002CA064(body);
    func_002C76C0(body, self->matrix);
    func_002C6DA0(body);
    func_002C705C(body);
    func_002C73F8(body);
    func_002C68B4(body);
    func_002464D0(body->shake);
}
