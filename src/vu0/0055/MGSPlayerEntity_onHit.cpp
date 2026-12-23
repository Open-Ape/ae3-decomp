#include "game/entity/MGSPlayerEntity.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline s128 setW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: interleave the new Y with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

extern "C" s32 MGSPlayerEntity_onHit(MGSPlayerEntity *self, Entity *, s32, const Hit *hit)
{
    if (self->body.invincible > 0.0f || self->body.stun > 0.0f || (self->body.flags & 0x2210010) || (self->body.debug & 4))
        return 0;
    self->body.flags |= 0x200000;
    self->body.knockSerial = hit->serial;
    self->body.damage = hit->power * 0.099999994f;
    s128 direction = setW(*(s128 *)&hit->direction, 0.0f);
    self->body.knockDirection = (simd::Vector)direction;
    s128 level = setY(direction, 0.0f);
    Vec flat = normalized((Vec)level);
    self->body.knockDirection = flat;
    *(s128 *)&self->body.knockPoint = *(s128 *)&hit->position;
    self->body.knockKind = hit->kind;
    return 1;
}
