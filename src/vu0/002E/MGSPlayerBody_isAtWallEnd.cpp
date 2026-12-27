/* Tests whether an actor can step to the side its stick points at: the way there must be clear at two heights, and so
 * must the space behind the point it would reach. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: use VU0 arithmetic and its constant vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");

namespace {
/* Layout inferred from the loads. */
struct Actor {
    u8 pad[0x210];
    Vec pos;
    u8 pad220[0x120];
    Vec dir;
    u8 pad350[0x340];
    s128 stick;
};

struct Hit {
    u8 pad[0x2C];
    u8 hit;
    u8 tail[3];
};
}

extern "C" {
/* matching device: the end points are passed as 128-bit integers, which keeps the shared one in a saved register. */
void LineHit_constructAnyRadius(Hit *, s128, s128, f32, s32, s32, s32);
s32 MGSPlayerBody_isAtWallEnd(Actor *);
}

static inline s128 raw(Vec v) { return (s128)v; }

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }

static inline Vec unit(Vec v)
{
    /* matching device: keep the reduction in the register used by the reciprocal square root. */
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec cross(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return __builtin_mips5900_vmulbc(8, vz, vz, 1, v);
}

static inline Vec up()
{
    Vec y = __builtin_mips5900_vsub(13, vz, vz, y);
    return __builtin_mips5900_vaddbc(2, vz, vz, 8, y);
}

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

s32 MGSPlayerBody_isAtWallEnd(Actor *self)
{
    Hit low, high, back;
    Vec side = scale(unit(scale(cross(self->dir, up()), -getX(self->stick))), 3.01f);

    Vec rise = (Vec)m2c_ee_vec4_bits(0, 2.0f, 0, 0);
    LineHit_constructAnyRadius(&low, raw(add(self->pos, rise)), raw(add(add(self->pos, side), rise)), 0.0f, 0, 0, 0);
    if (low.hit)
        return 0;

    rise = (Vec)m2c_ee_vec4_bits(0, 5.5f, 0, 0);
    s128 end = raw(add(add(self->pos, side), rise));
    LineHit_constructAnyRadius(&high, raw(add(self->pos, rise)), end, 0.0f, 0, 0, 0);
    if (high.hit)
        return 0;

    LineHit_constructAnyRadius(&back, end, raw(sub((Vec)end, scale(self->dir, 10.0f))), 0.0f, 0, 0, 0);
    return !back.hit;
}
