/* Turns the owner's direction towards an input vector or its opposite, whichever is closer, and moves the owner
   along it. While a timer runs, the input is blended with the direction the owner faced before. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and the VU0 constant vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");

/* Layout inferred from the loads and the neighbouring functions. */
struct State {
    u8 pad0[0x220];
    Vec dir;         /* 0x220 */
    Vec delta;       /* 0x230 */
    u8 pad240[0x10];
    Vec turn;        /* 0x250 */
    u8 pad260[0x110];
    Vec facing;      /* 0x370 */
    u8 pad380[0x300];
    Vec input;       /* 0x680 */
    u8 pad690[0x44];
    f32 speed;       /* 0x6D4 */
    u8 pad6D8[0x1C];
    u32 flags;       /* 0x6F4 */
    u8 pad6F8[0x28];
    f32 timer;       /* 0x720 */
#ifndef VERSION_SCPS_15096
    u8 pad724[0x2C];
    f32 scale;       /* 0x750 */
#endif
};

extern "C" {
extern f32 D_00635488; /* subtracted from the timer in every call */
f32 func_0036DBF4(f32);
void func_002E5424(State *self);
}

static inline bool less(f32 a, f32 b) { return a < b; }

static inline f32 magnitude(f32 x)
{
    f32 r;
    /* matching device: written out, the instruction is scheduled later than the builtin. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(d));
    return x;
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec unit(Vec v)
{
    /* matching device: one variable holds the squared length and then the unit vector. */
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec unitY()
{
    Vec v; /* its lanes are written by the two operations */
    v = __builtin_mips5900_vsub(13, vz, vz, v);
    return __builtin_mips5900_vaddbc(2, vz, vz, 8, v);
}

static inline Vec pack(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: pack ZW before XY. */
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return (Vec)m2c_ee_ppacw(zw, xy);
}

void func_002E5424(State *self)
{
    f32 speed = self->speed;
    Vec in, goal;
    goal = in = self->input;
    if (speed <= 0.2f || dot(unit(in), self->facing) > 0.8f)
        self->timer = -1.0f;
    if (self->timer > 0.0f) {
        f32 blend = self->timer * 0.5f;
        goal = unit(add(scale(in, 1.0f - blend), scale(self->facing, blend)));
        self->timer -= D_00635488;
        if (self->timer <= 0.0f)
            self->timer = -1.0f;
    }

    f32 zero = 0.0f;
    if (speed > zero) {
        f32 sign = 1.0f;
        Vec dir = self->dir;
        if (dot(dir, goal) < zero)
            sign = -1.0f;
        /* matching device: compute the product again. */
        asm("" : "+j"(dir));
        f32 closeness = magnitude(dot(dir, goal));
        bool turning = less(closeness, func_0036DBF4(speed * 0.785398185f));
        if (turning) {
            /* Too far apart to blend: turn at a fixed rate instead. */
            Vec up = unitY();
            if (dot(cross(self->dir, goal), up) < zero)
                self->turn = add(self->turn, pack(zero, self->speed * -0.0785398111f, zero, zero));
            else
                self->turn = add(self->turn, pack(zero, self->speed * 0.0785398111f, zero, zero));
        } else {
            self->dir = add(scale(self->dir, 0.79999995f), scale(scale(goal, sign), 0.2f));
            self->dir = unit(self->dir);
            self->speed *= 0.2f;
            self->flags &= ~0x4000000;
#ifdef VERSION_SCPS_15096
            self->delta = add(self->delta, scale(scale(self->dir, self->speed), sign));
#else
            self->delta = add(self->delta, scale(scale(scale(self->dir, self->speed), sign), self->scale));
#endif
            if (sign < zero)
                self->flags |= 0x4000000;
        }
    }
}
