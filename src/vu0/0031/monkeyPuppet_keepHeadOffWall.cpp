/* Slows a forward speed when the ground ahead of a character's head is blocked, and moves the character by it. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* Layouts and names are inferred from this function and its callees. */
struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, pos; };
struct Body {
    u8 pad0[0x40];
    Vec position, direction;
};
struct Trace {
    Vec point, normal;
    u8 pad20[8];
    s32 index;
    bool hit;
};

extern "C" {
extern const Name D_00707770, D_00707790;
s32 Puppet_findNode(Body *, const Name *, s32);
/* matching device: the matched definition returns this address as an s32. */
Matrix *Puppet_getNodeMatrices(Body *);
void LineHit_construct(Trace *, s128, s128, s32, s32, s32);
void Puppet_setOffset(Body *, Vec *, bool);
}

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getZ(s128 v) { return getX(m2c_ee_pcpyud(v, 0)); }
static inline s128 raw(Vec v) { return (s128)v; }

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }
static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return getX(raw(d));
}
static inline Vec UnitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return v;
}
static inline Vec UnitZ()
{
    Vec v;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    v = __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
    return v;
}
static inline f32 absolute(f32 x)
{
    /* matching device: the compiler's own absolute value is scheduled earlier. */
    asm("abs.s %0,%1" : "=f"(x) : "f"(x));
    return x;
}
static inline s32 less(f32 a, f32 b) { return a < b; }

static inline s128 JointPosition(Body *body, const Name *name)
{
    s32 index = Puppet_findNode(body, name, 0);
    Matrix *joint = Puppet_getNodeMatrices(body);
    joint += index;
    return joint->pos;
}

extern "C" void monkeyPuppet_keepHeadOffWall(f32 *speed, Body *body)
{
    Name bone;
    Trace trace;
    f32 depth = 0.0f;
    bone = D_00707770;
    f32 top = getZ(JointPosition(body, &bone)) * 0.9f;
    bone = D_00707790;
    f32 eye = getZ(JointPosition(body, &bone)) * 1.1f;
    s32 beyond = less(absolute(top), absolute(eye));
    Vec from = add(body->position, scale(UnitY(), 2.0f));
    Vec forward = body->direction;
    f32 reach = beyond ? eye : top;
    Vec to = add(from, scale(forward, reach));
    LineHit_construct(&trace, raw(from), raw(to), 0, 0, 0);
    if (trace.hit)
        depth = dot(body->direction, sub(trace.point, to));
    *speed = *speed * 0.7f + depth * 0.3f;
    Vec step = scale(UnitZ(), *speed);
    Puppet_setOffset(body, &step, false);
}
