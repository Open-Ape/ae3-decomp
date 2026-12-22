#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* Inferred from the reads below and the hit records of the neighbouring handlers. */
struct Hit {
    s128 direction, point;
    f32 power;
    u8 pad24[0xC];
    s128 normal;
    s64 attacker;
};
struct Actor {
    u8 pad0[0x430];
    s128 knockDirection, knockPoint;
    u8 pad450[0x290];
    s128 knockNormal;
    u8 pad6F0[0x40];
    s64 attacker;
    u8 pad738[8];
    f32 invincible;
    u8 pad744[0x20];
    s32 flags;
    u8 pad768[4];
    s32 options;
    u8 pad770[0x28];
    f32 stun;
    u8 pad79C[0x20];
    f32 damage;
};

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

extern "C" s32 func_00550CB8(Actor *self, s32, s32, const Hit *hit)
{
    if (self->invincible > 0.0f || self->stun > 0.0f || (self->flags & 0x2210010) || (self->options & 4))
        return 0;
    self->flags |= 0x200000;
    self->attacker = hit->attacker;
    self->damage = hit->power * 0.099999994f;
    s128 direction = setW(hit->direction, 0.0f);
    self->knockDirection = direction;
    s128 level = setY(direction, 0.0f);
    Vec flat = normalized((Vec)level);
    self->knockDirection = (s128)flat;
    self->knockPoint = hit->point;
    self->knockNormal = hit->normal;
    return 1;
}
