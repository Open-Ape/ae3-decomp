/* Tests the ground beside an actor: a segment goes down from above the point the stick points at to a given depth below
 * the actor's height. */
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
    u8 pad6A0[0x98];
    f32 height;
};

struct Hit {
    u8 pad[0x2C];
    u8 hit;
    u8 tail[3];
};
}

extern "C" {
/* matching device: the end points are passed as 128-bit integers. */
void LineHit_constructAnyRadius(Hit *, s128, s128, f32, s32, s32, s32);
s32 MGSPlayerBody_hasGroundBeside(Actor *self, f32 distance, f32 depth);
}

static inline s128 raw(Vec v) { return (s128)v; }

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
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

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: put Y beside X and retain the high pair. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

s32 MGSPlayerBody_hasGroundBeside(Actor *self, f32 distance, f32 depth)
{
    Hit ground;
    Vec side = unit(scale(cross(self->dir, up()), -getX(self->stick)));
    Vec beside = add(self->pos, scale(side, distance + 2.5f));
    s128 start = raw(add(beside, (Vec)m2c_ee_vec4_bits(0, 6.0f, 0, 0)));
    s128 end = setY(start, self->height - depth);
    LineHit_constructAnyRadius(&ground, start, end, 0.0f, 0, 0, 0);
    return ground.hit != 0;
}
