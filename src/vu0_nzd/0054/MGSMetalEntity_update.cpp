#include "game/entity/MGSMetalEntity.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));

typedef void (*Update)(MGSMetalBody *);

extern "C" {
extern f32 D_00635488;
extern const Update D_00693A80[];
extern simd::Octaword D_006FB4B0;
void func_002C691C(MGSMetalBody *);
void func_002C5FBC(MGSMetalBody *, const simd::Octaword *);
void func_002CA064(MGSMetalBody *);
void func_002C76C0(MGSMetalBody *, void *);
void func_002C6DA0(MGSMetalBody *);
void func_002C705C(MGSMetalBody *);
void func_002C73F8(MGSMetalBody *);
void func_002C68B4(MGSMetalBody *);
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

extern "C" void MGSMetalEntity_update(MGSMetalEntity *self)
{
    MGSMetalBody *body = &self->body;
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
    D_00693A80[self->body.mode](body);
    Vec point = blend(body->start, body->end, (body->progress + body->progressOffset) * 0.01f);
    body->position = (Vec)setW((s128)point, 1.0f);
    simd::Octaword name = D_006FB4B0;
    func_002C5FBC(body, &name);
    func_002CA064(body);
    func_002C76C0(body, &self->blender);
    func_002C6DA0(body);
    func_002C705C(body);
    func_002C73F8(body);
    func_002C68B4(body);
    func_002464D0(body->hitEffect);
}
