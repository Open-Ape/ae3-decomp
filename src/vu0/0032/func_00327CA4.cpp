/* matching device: enable VU0 for the diagonal scale matrix. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: the fixed unit vector supplies the translation row. */
register Vec unit asm("vf0");

struct Name { u128 lo, hi; };
struct Model { u8 pad[0xFC]; void *animator; };
struct Owner { Model *model; };
struct State {
    u8 pad[4];
    Owner *owner;
    u8 pad8[0x64];
    void *actor;
    u8 pad70[0x10];
    u8 flag;
    u8 pad81[0x43];
    f32 t;
};
struct Matrix { u128 x, y, z, w; };
struct Scale { Vec x, y, z, w; };

extern "C" {
extern const Name D_0070B050;
void func_00441F40(void *);
Matrix *func_0023CDB4(void *);
s32 func_0023C168(void *, const Name *);
void func_0023CF80(void *);
void func_00344644(void *, Owner *, s32);
void func_00327DFC(State *);
}

static inline Scale Diagonal(s128 packed)
{
    Scale result;
    Scale m;
    func_00441F40(&m);
    Vec v = (Vec)packed;
    m.x = __builtin_mips5900_vsub(14, v, v, v);
    result.y = m.y = __builtin_mips5900_vsub(13, v, v, v);
    result.z = m.z = __builtin_mips5900_vsub(11, v, v, v);
    result.w = m.w = unit;
    result.x = m.x;
    return result;
}

extern "C" void func_00327CA4(State *self)
{
    void *animator = self->owner->model->animator;
    Matrix *matrices = func_0023CDB4(animator);
    Name name = D_0070B050;
    Matrix *p = matrices + func_0023C168(animator, &name);
    u128 saved = p->w;
    f32 xy = self->t * 0.4f + 1.0f;
    f32 z = self->t * 1.5f + 1.0f;
    s128 factors = m2c_ee_vec4_bits(xy, xy, z, 0.0f);
    Scale m = Diagonal(factors);
    p->x = (u128)m.x;
    p->y = (u128)m.y;
    p->z = (u128)m.z;
    p->w = saved;
    func_0023CF80(animator);
    if (!self->flag) {
        Owner *owner = self->owner;
        func_00344644(self->actor, owner, 8);
    }
    func_00327DFC(self);
}
