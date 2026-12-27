#include "common.h"
#include "m2c_ee_packed.h"
#include "random_range.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

namespace {

/* Layouts inferred from the name copies and the effect handle accessors. */
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Body {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x370];
    u8 sound[0xA0];
    s32 flags;
};
struct Impact {
    void (**vtable)(Impact *);
    u8 pad4[12];
    s128 position;
    u8 pad20[0x4C];
    Body *body;
    u8 pad70[12];
    s32 type;
};
struct Effect { u8 pad[8]; f32 scale; };

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: extract the low word as float bits. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline Vec sumXYZ(Vec p)
{
    p = __builtin_mips5900_vaddbc(11, p, p, 2, p);
    return __builtin_mips5900_vaddbc(15, p, p, 4, p);
}

static inline Vec normalize(Vec v)
{
    /* matching device: vf0 supplies the constant numerator. */
    register Vec unit asm("vf0");
    /* The squared length and the unit vector are one variable, so the unit vector takes the
       squared length's register (vf2). */
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

}

extern "C" {
extern f32 game_pictureTime;
extern const char D_007127E8[], D_00712800[], D_00712818[], D_00712838[];
void *effects_playAlong(void *, s128 *, s128, s128, s128);
void *EffectHandle_playback(u16 *);
void *effects_playAt(void *, s128 *, s128);
void Octaword_fromText(Name *, const char *);
f32 stage_getCatchScale();
s32 PlayerBody_isInAir(Body *);
f32 fastCos(f32);
void cameras_shake(f32, f32, f32, f32);
void cameraPunch_start(f32, f32, f32);
void PlayerEffects_playSound(void *, const char *);

/* Plays the burst and sound as a caught target disappears, with extra camera effects for some catches. */
void CatchTarget_sendOff(Impact *self, s128 dir, u8 shake, s128 axis)
{
    Handle handle;
    Name name;
    s128 pos = self->position;
    bool special = self->type == 2;
    f32 scale = randomRange(0.7f, 0.85f);
    if (self->body->flags & 0x80)
        scale += stage_getCatchScale() * 0.3f;
    Octaword_fromText(&name, D_007127E8);
    s128 size = m2c_ee_vec4_bits(scale, scale, scale, 0);
    effects_playAlong(&handle, &name.lo, pos, size, dir);
    ((u8 *)EffectHandle_playback(&handle.id))[1] = 1;
    if (special) {
        ((Effect *)EffectHandle_playback(&handle.id))->scale = 0.9f;
    } else if (!PlayerBody_isInAir(self->body)) {
        Body *body = self->body;
        Vec p = (Vec)setY(body->position, body->height);
        Vec delta = __builtin_mips5900_vsub(15, p, (Vec)pos, p);
        Vec normal = normalize(delta);
        Vec dot = sumXYZ(__builtin_mips5900_vmul(15, (Vec)axis, normal, delta));
        f32 angle = getX((s128)dot);
        if (angle > fastCos(1.04719734f)) {
            Effect *entry = (Effect *)EffectHandle_playback(&handle.id);
            entry->scale = Random_float(&gameRandom, 1.5f, 2.2f);
        }
    }

    Octaword_fromText(&name, D_00712800);
    Vec up = (Vec)m2c_ee_vec4_bits(0, 4.0f, 0, 0);
    Vec point = __builtin_mips5900_vadd(15, (Vec)pos, up, up);
    effects_playAt(&handle, &name.lo, (s128)point);
    ((u8 *)EffectHandle_playback(&handle.id))[1] = 1;
    if (shake) {
        cameras_shake(-0.7f, 3.0f, game_pictureTime * 80.0f, 0.0f);
        f32 depth = randomRange(-5.0f, -20.0f);
        f32 angle = randomRange(10.0f, 30.0f);
        cameraPunch_start(angle * game_pictureTime, 0.0f, depth);
    }
    if (special)
        cameras_shake(-0.4f, 3.0f, 1.0f, 0.0f);
    const char *sound = Random_int(&gameRandom, 0, 100) < 50 ? D_00712818 : D_00712838;
    PlayerEffects_playSound(self->body->sound, sound);
    self->vtable[10](self);
}
}
