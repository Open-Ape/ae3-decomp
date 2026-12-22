/* matching device: -fforce-addr forms the address of the angle before the branch. */
#include "common.h"

/* matching device: convert to an integer and back in the FPU. */
static inline f32 Whole(f32 x)
{
    f32 f;
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(f) : "f"(x));
    return f;
}

/* matching device: max.s and min.s. */
static inline f32 Max(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 Min(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }

/* Brings an angle back into the range -pi to pi. */
static inline f32 Wrap(f32 a)
{
    if (a < 0.0f) {
        f32 v = a - 3.1415927f;
        return (v - Whole(v / 6.2831855f) * 6.2831855f) + 3.1415927f;
    }
    f32 v = a + 3.1415927f;
    return (v - Whole(v / 6.2831855f) * 6.2831855f) - 3.1415927f;
}

extern f32 D_00635488;

/* Inferred from use: a turning angle and a damped spring that follows the change of an input. */
struct Sway {
    u8 pad[0x120];
    f32 angle, speed;
    f32 pos, vel;
    f32 input, prev;
};

extern "C" void func_0033543C(Sway *self)
{
    f32 input = self->input, speed = self->speed;
    f32 delta = Max(input - self->prev, -6.0f);
    delta = Min(delta, 6.0f);
    self->angle = Wrap(self->angle + speed);

    self->pos += self->vel * D_00635488;
    delta *= 0.2f;
    self->speed = speed * 0.9f;
    self->prev = input;
    self->vel -= self->pos * 25.0f;
    self->pos += delta;
    self->vel -= self->vel * 0.2f;
}
