#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

struct Random;

/* A model thrown out of its place: it waits, then falls, bounces on the floor and spins until its time is up.
   Names are inferred. */
struct Item {
    s128 row[3];
    s128 position;
    s128 velocity;
    s128 axis;
    void *model;
    f32 delay;
    f32 time;
    f32 angle;
    f32 spin;
};

extern "C" {
extern f32 D_00635484, D_00635488;
extern Random D_00698E48;
f32 func_0036F548(Random *, f32, f32);
s32 func_0022130C(Item *, f32);
}

static inline s128 Scale(s128 v, f32 k) { return (s128)__builtin_mips5900_vmulf(15, (Vec)v, k, (Vec)v); }
static inline s128 Add(s128 a, s128 b) { return (s128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a); }

static inline f32 Truncate(f32 x)
{
    f32 r;
    /* matching device: truncate entirely in floating point registers. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

static inline f32 Remainder(f32 x, f32 y) { return x - Truncate(x / y) * y; }

static inline f32 WrapAngle(f32 a)
{
    if (a < 0.0f) return Remainder(a - 3.1415927f, 6.2831855f) + 3.1415927f;
    return Remainder(a + 3.1415927f, 6.2831855f) - 3.1415927f;
}

static inline void Turn(f32 &angle, f32 by) { angle = WrapAngle(angle + by); }

static inline f32 GetY(s128 v)
{
    f32 y;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(v)));
    return y;
}

static inline s128 WithY(s128 v, f32 y)
{
    s128 low;
    /* matching device: replace Y without converting the other lanes. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

/* Moves the item for one frame; returns 0 when its time is up. */
s32 func_0022130C(Item *self, f32 floor)
{
    f32 dt = D_00635488;
    self->delay -= dt;
    if (self->delay > 0.0f) {
        f32 by = self->spin * func_0036F548(&D_00698E48, -1.2f, 1.5f) * dt;
        Turn(self->angle, by);
        return 1;
    }
    self->time -= dt;
    if (self->time < 0.0f) return 0;

    s128 speed = self->velocity;
    s128 position = Add(self->position, Scale(speed, dt));
    f32 rate = 60.0f / D_00635484;
    f32 drag = 1.0f - rate * 0.03f;
    f32 spinDrag = 1.0f - rate * 0.01f;
    f32 y = GetY(position);
    if (y < floor) {
        y = floor;
        self->velocity = WithY(speed, 0.0f);
        drag = spinDrag = 0.8f;
    }
    self->velocity = Scale(self->velocity, drag);
    self->velocity = Add(self->velocity, m2c_ee_vec4_bits(0.0f, -5.4f, 0.0f, 0.0f));
    position = WithY(position, y);
    f32 spin = self->spin;
    Turn(self->angle, spin * dt);
    self->position = position;
    self->spin = spin * spinDrag;
    return 1;
}
