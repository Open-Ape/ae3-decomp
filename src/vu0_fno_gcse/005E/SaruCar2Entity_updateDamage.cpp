#include "common.h"
#include "m2c_ee_packed.h"
#include "game/entity/SaruCar2Entity.h"

/* effects_playAt takes the position as a one-quadword structure. */
struct Vec4 { s128 q; };
struct Name { s128 lo, hi; };
struct Handle { s16 index, serial; };
struct Effect { u8 pad[0x40]; s128 scale; };
struct Shake { u8 pad[0x10]; s128 offset; s32 active; u8 pad24[0xC]; };
struct Wheel { u8 pad[0x28]; s32 contact; u8 pad2C[0x1E4]; };

extern "C" {
extern f32 game_pictureTime;
extern s32 D_0064991C;
extern u8 gameRandom[];
extern const Name D_00719D80, D_00719DA0, D_00719DC0, D_00719DE0;
extern const char D_00719E00[];
void boss_ColorFlash_update(Shake *);
void *colorFlash_getDamageKeys();
void boss_ColorFlash_start(Shake *, void *, f32, f32);
f32 Random_nextFloat(void *);
s32 Random_int(void *, s32, s32);
void *EntityModel_getModel(void *);
void Model_setFog(void *, s128, f32);
void Model_enableFog(void *, s32);
s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);
void sound_play(const Name *);
void Octaword_fromText(Name *, const char *);
void effects_playAt(Handle *, const Name *, Vec4);
s32 EffectHandle_isAlive(Handle *);
Effect *EffectHandle_placement(Handle *);
s128 simd_Vector_make(f32, f32, f32, f32);
s32 SHandle_isAlive(s32);
void *SHandle_h2p(s32);
void SoundEffect_setPitch(void *, s32);
}

static inline f32 low(s128 v)
{
    f32 f;
    /* matching device: read the low word of a quadword register as a float. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 magnitude(f32 value)
{
    f32 result;
    /* matching device: preserve the EE absolute-value operation. */
    __asm__("abs.s %0,%1" : "=f"(result) : "f"(value));
    return result;
}
static inline f32 getW(s128 v) { return low(m2c_ee_prot3w(m2c_ee_pcpyud(v, 0))); }
static inline s128 point(s128 p)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, p)), p);
}

/* Works off a hit that was noted: one life less, sparks and flashes when few are left, and one full spin; without
 * lives the car stops being active. */
extern "C" void SaruCar2Entity_updateDamage(SaruCar2Entity *self)
{
    Handle handle;
    Name effect;
    Name name;
    Shake *shake = (Shake *)&self->target.vtable;
    boss_ColorFlash_update(shake);
    if (self->fBAC == 2) {
        if (self->settings.f118 >= 2 && Random_nextFloat(gameRandom) < 0.01666666567f)
            boss_ColorFlash_start(shake, colorFlash_getDamageKeys(), 1.0f, 1.0f);
    } else if (self->fBAC < 2) {
        if (!self->fBF0) {
            self->fBF0 = true;
            Octaword_fromText(&name, D_00719E00);
            Handle *smoke = (Handle *)&self->fBF2;
            effect = name;
            effects_playAt(&handle, &effect, *(Vec4 *)&self->position);
            *smoke = handle;
            if (EffectHandle_isAlive(smoke))
                EffectHandle_placement(smoke)->scale = simd_Vector_make(5.0f, 5.0f, 5.0f, 1.0f);
        }
        if (Random_nextFloat(gameRandom) < 0.08333332837f) {
            boss_ColorFlash_start(shake, colorFlash_getDamageKeys(), 1.0f, 1.0f);
            if (self->active) {
                name = D_00719D80;
                s32 sound = sound_playAt(&name, ((Vec4 *)&self->position)->q, 64, 64, 0, 0, 0, 1.0f);
                if ((u8)SHandle_isAlive(sound)) {
                    s32 pitch = Random_int(gameRandom, -0xED8, 0x7D0) + 0x1000;
                    SoundEffect_setPitch(SHandle_h2p(sound), pitch);
                }
            }
        }
    }
    if (self->target.f20) {
        s128 offset = self->target.f10;
        Model_setFog(EntityModel_getModel(self->model), point(offset), getW(offset));
    } else {
        Model_enableFog(EntityModel_getModel(self->model), 0);
    }

    self->fBF8 = 1.0f;
    switch (self->fB98) {
    case 0:
        self->hitTime += game_pictureTime;
        self->hitTurn = self->fBA0 = 0.0f;
        if (self->hit) {
            self->fBA0 = 0.06283184886f;
            if (D_0064991C == 6)
                self->fBA0 = 0.1884955466f;
            if (self->hitShape != 0 && self->hitShape != 2)
                self->fBA0 = -self->fBA0;
            boss_ColorFlash_start((Shake *)&self->target.vtable, colorFlash_getDamageKeys(), 1.0f, 0.1f);
            name = D_00719DA0;
            sound_play(&name);
            self->hit = false;
            if (--self->fBAC <= 0)
                self->active = false;
            self->fB98 = 1;
        }
        break;
    case 1:
        self->hitTurn += self->fBA0;
        self->fBF8 = 1.6f;
        for (s32 i = 0; i < 2; i++)
{
            u8 *entry = (u8 *)self + i * sizeof(Wheel);
            ((Wheel *)((SaruCar2Entity *)entry)->wheels[0].data)[0].contact = 0;
        }
        if (!(self->updates & 7)) {
            name = D_00719DC0;
            sound_playAt(&name, ((Vec4 *)&self->position)->q, 64, 64, 0, 0, 0, 1.0f);
        }
        if (magnitude(self->hitTurn) > 6.283185482f) {
            name = D_00719DE0;
            sound_playAt(&name, ((Vec4 *)&self->position)->q, 64, 64, 0, 0, 0, 1.0f);
            self->fB98 = 0;
            self->hitTurn = self->fBA0 = 0.0f;
        }
        break;
    }
}
