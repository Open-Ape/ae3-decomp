/* matching device: enable VU0 for point and direction calculations. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the unit numerator and translation weight. */
register Vec unit asm("vf0");

/* The model matrix and the vector toward the second point suggest a target. */
struct Target { u8 pad[0x30]; Vec point; };
struct Model { u8 pad[0x690]; Vec x, y, z, pos; };
struct State {
    u32 field;
    void *owner;
    u8 pad8[0x64];
    Model *model;
    u8 pad70[0x10];
    Target *target;
    u8 pad84[12];
    Vec pos, dir;
    s128 scale;
};

extern "C" void func_00344644(Model *, void *, s32);

static inline Vec Length2(Vec v)
{
    Vec sq = __builtin_mips5900_vmul(15, v, v, v);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    return __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
}

extern "C" void func_00337E50(State *self)
{
    void *owner = self->owner;
    func_00344644(self->model, owner, 8);
    Model *m = self->model;
    Vec v = (Vec)m2c_ee_vec4_bits(-5.5f, -2.25f, 12.0f, 0.0f);
    Vec t = __builtin_mips5900_vmulbc(15, m->x, v, 1, m->x);
    t = __builtin_mips5900_vmaddbc(15, t, m->y, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m->z, v, 4, t);
    Vec pos = __builtin_mips5900_vmaddbc(15, t, m->pos, unit, 8, t);
    self->pos = pos;
    if (self->target) {
        Vec up = (Vec)m2c_ee_vec4_bits(0, 3, 0, 0);
        Vec dest = __builtin_mips5900_vadd(15, self->target->point, up, up);
        Vec delta = __builtin_mips5900_vsub(15, dest, pos, dest);
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, Length2(delta), 1));
        self->dir = __builtin_mips5900_vmulf(15, delta, inv, delta);
        Vec sq = Length2(delta);
        f32 length;
        /* matching device: use the low word as the squared length. */
        asm("sll %0,%1,0" : "=r"(length) : "r"(sq));
        f32 scale = (__builtin_sqrtf(length) * 0.1f) <? 4.0f;
        self->scale = m2c_ee_vec4_bits(1, scale, 1, 0);
    }
}
