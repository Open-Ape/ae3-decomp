/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: pack the scalar pairs before joining them into one quadword. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
    }
};

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec o;
    o = __builtin_mips5900_vsub(15, (Vec)a.q, (Vec)b.q, o);
    return Vec4((u128)o);
}

struct Name {
    u128 lo, hi;
    Name() {}
    Name(const Name &o) : lo(o.lo), hi(o.hi) {}
};

struct Handle {
    u16 index, generation;
};

struct Effect {
    u8 pad0[0x40];
    u128 scale;
};

struct Self {
    u8 pad0[0xA0];
    u128 scale;
    u8 padB0[0x300 - 0xB0];
    Name effect;
    u8 pad320[0x360 - 0x320];
    Vec4 position;
};

extern "C" {
extern const Name D_007169B0;
Name Octaword_fromText(const char *) throw();
void effects_playAt(Handle *, const Name &, u128) throw();
s32 EffectHandle_isAlive(Handle *) throw();
Effect *EffectHandle_placement(Handle *) throw();
u128 getPlayerPosition() throw();
f32 Vector_dot(u128, u128) throw();
void cameras_shake(f32, f32, f32, f32) throw();
void vibration_play(s32, const Name &, f32, f32) throw();
void BulletEntity_Cannon_explode(Self *self);
}

static inline f32 length(const Vec4 &v) { return __builtin_sqrtf(Vector_dot(v.q, v.q)); }

static inline s32 named(Self *self, Name &empty)
{
    empty.lo = 0;
    u128 lo = self->effect.lo;
    /* matching device: keep the second store after the first name load. */
    *(volatile u128 *)&empty.hi = 0;
    s32 first = sameNameAsm3(lo, 0);
    s32 r = 0;
    if (first)
        r = sameNameAsm3(self->effect.hi, 0) != 0;
    /* matching device: keep the inversion as a separate XOR. */
    return r ^ 1;
}

/* Shows the explosion of the ball, shakes the picture less the farther the player is, and lets the controller vibrate;
 * does nothing if no effect is set. */
void BulletEntity_Cannon_explode(Self *self)
{
    const Name *key = &self->effect;
    Name empty;
    if (named(self, empty)) {
        Name name = Octaword_fromText((const char *)key);
        Handle handle;
        effects_playAt(&handle, name, self->position.q);
        if (EffectHandle_isAlive(&handle))
            EffectHandle_placement(&handle)->scale = self->scale;
        Vec4 position = self->position;
        f32 volume = 1.0f, pitch = 0.5f;
        f32 distance = length(position - Vec4(getPlayerPosition()));
        cameras_shake((volume - distance * 0.00666666636f) * pitch, 3.0f, 0.300000012f, 20.0f);
        vibration_play(0, Name(D_007169B0), volume, pitch);
    }
}
