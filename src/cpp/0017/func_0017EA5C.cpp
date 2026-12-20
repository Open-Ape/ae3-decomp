#include "m2c_ee_packed.h"

/* The fields describe vertical movement along a quadratic curve over a fixed duration. */
struct Body { u8 pad[0x40]; s128 position; };
struct Motion {
    u8 pad[4];
    Body *body;
    u8 pad8[4];
    s32 mode;
    f32 quadratic, linear, base, duration, elapsed;
    bool disabled;
};

extern f32 D_00635488;
extern "C" s32 func_0018B5E8(void *, s32);
extern "C" s32 func_00276234(Body *, const s128 *);

static inline s128 withHeight(s128 position, f32 y)
{
    s128 xy;
    /* matching device: the low pair takes X from the position and Y from the scalar. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(position));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(position, position), xy);
}

extern "C" s32 func_0017EA5C(Motion *self, void *steps)
{
    self->elapsed += D_00635488;
    f32 t = self->elapsed / self->duration;
    f32 y = self->base + (self->quadratic * t * t + self->linear * t);
    s128 pos = withHeight(self->body->position, y);
    func_00276234(self->body, &pos);
    if (!self->disabled &&
        (self->mode == 1 ? -self->linear / (2.0f * self->quadratic) <= t
                         : self->elapsed >= self->duration))
        func_0018B5E8(steps, 2);
    return 0;
}
