#include "common.h"

typedef struct { u128 lo, hi; } Name;
typedef int Words __attribute__((vector_size(16)));

static inline Words Pair(f32 x, f32 y)
{
    Words p;
    /* matching device: pack two scalar lanes without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words zw = Pair(z, w);
    Words xy = Pair(x, y);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

void Octaword_fromText(Name *, const char *);
void *EffectHandle_playback(u16 *);
/* The fourth argument carries a complete scale vector. The callee ignores it. */
void *effects_playAlong(void *, Name *, s128, s128, s128);
extern const char D_00712078[];
void cameras_shake(f32, f32, f32, f32);
void PlayerEffects_playSoundAtBody(void *, const char *);
void PlayerBody_startHitStop(void *, s32);
s32 colorFlash_getWhiteKeys(void);
void boss_ColorFlash_start(void *, s32, f32, f32);
extern const char D_007120E0[];

/* Shows sparks, a white flash and a short stop when the player throws an attack back or catches it with the shield. */
void PlayerEffects_playShieldHit(u8 **self, s128 point, s128 axis)
{
    u16 handle[8];
    Name key;
    cameras_shake(0.3f, -1.5f, 0.4f, 0.0f);
    PlayerEffects_playSoundAtBody(self, D_007120E0);
    Octaword_fromText(&key, D_00712078);
    s128 scale = (s128)Pack(1, 1, 1, 0);
    effects_playAlong(handle, &key, point, scale, axis);
    ((u8 *)EffectHandle_playback(handle))[1] = 1;
    PlayerBody_startHitStop(*self, 6);
    u8 *obj = *(u8 **)(*self + 740);
    void *target = (*(void ***)(obj + 4))[2];
    boss_ColorFlash_start(target, colorFlash_getWhiteKeys(), 0.7f, 0.7f);
}
