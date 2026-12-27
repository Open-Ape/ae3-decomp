#include "game/entity/MGSGrenadeEntity.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

extern "C" {
extern f32 game_pictureTime;
Vec simd_withW(Vec, f32);
f32 fastSin(f32);
f32 fastCos(f32);
}

static inline f32 lowInF1(Vec v)
{
    /* matching device: read the low word as a scalar, in the register retail uses. */
    register f32 f asm("$f1");
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 low(Vec v)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline Vec products(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return d;
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
    return d;
}

static inline Vec cross(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    v = __builtin_mips5900_vmulbc(8, unit, unit, 1, v);
    return v;
}

static inline Vec UnitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return v;
}

static inline f32 lesser(f32 a, f32 b)
{
    /* matching device: issue min.s right after the product it reads. */
    asm("min.s %0,%0,%1" : "+f"(a) : "f"(b));
    return a;
}

static inline Vec axisAngle(Vec v, f32 half)
{
    f32 sine = fastSin(half);
    Vec xyz = __builtin_mips5900_vmulf(15, v, sine, v);
    return simd_withW(xyz, fastCos(half));
}

/* Quaternion product, the inline form of simd_multiplyQuaternions. */
static inline Vec compose(Vec a_, Vec b)
{
    /* matching device: hold the first operand in vf1, as simd_multiplyQuaternions pins its operands. */
    register Vec a asm("vf1") = a_;
    Vec m, r, t;
    r = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    m = __builtin_mips5900_vmul(15, a, b, m);
    r = __builtin_mips5900_vmaddbc(15,
        __builtin_mips5900_vmaddbc(15, __builtin_mips5900_vmulbc(15, b, a, 8, b), a, b, 8, a), r, unit, 8, r);
    t = __builtin_mips5900_vsubbc(15, m, m, 1, t);
    t = __builtin_mips5900_vmsubbc(15, t, unit, m, 2, t);
    r = __builtin_mips5900_vmsubbc(8, t, unit, m, 4, r);
    return r;
}

static inline Vec normalized4(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vmaddbc(15,
        __builtin_mips5900_vmaddbc(15,
            __builtin_mips5900_vmaddbc(15, __builtin_mips5900_vmulbc(15, unit, d, 1, d), unit, d, 2, d),
            unit, d, 4, d),
        unit, d, 8, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 8));
    v = __builtin_mips5900_vmulf(15, v, inv, v);
    return v;
}

extern "C" void MGSGrenadeEntity_update(MGSGrenadeEntity *self)
{
    self->timer -= game_pictureTime;
    if ((bool)(self->flags & 1))
        return;
    self->next = __builtin_mips5900_vadd(15, self->current, self->velocity, self->current);
    Vec velocity = __builtin_mips5900_vsub(15, self->velocity, (Vec)m2c_ee_vec4_bits(0.0f, 0.1f, 0.0f, 0.0f), self->velocity);
    velocity = __builtin_mips5900_vmulf(15, velocity, 0.98f, velocity);
    self->velocity = velocity;

    f32 length = __builtin_sqrtf(lowInF1(products(velocity, velocity)));
    f32 angle = lesser(length * 0.157079622f, 3.14159274f);
    Vec direction = normalized(self->velocity);
    f32 dot = low(products(direction, UnitY()));
    Vec axis = cross(UnitY(), direction);
    if (__builtin_fabsf(dot) > 0.999989986f)
        return;
    axis = normalized(axis);
    self->rotation = normalized4(compose(axisAngle(axis, angle * 0.5f), self->rotation));
}
