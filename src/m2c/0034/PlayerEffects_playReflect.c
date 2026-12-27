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
s32 player_getCostume(void);
extern const char D_00712088[], D_00712098[];

/* Shows the spark and plays the sound of a blow that bounces off something hard, with a short shake of the picture. */
void PlayerEffects_playReflect(void *self, s128 point, s128 axis)
{
    u16 handle[8];
    Name key;
    Octaword_fromText(&key, D_00712078);
    s128 scale = (s128)Pack(1, 1, 1, 0);
    effects_playAlong(handle, &key, point, scale, axis);
    ((u8 *)EffectHandle_playback(handle))[1] = 1;
    cameras_shake(0.15f, 2.0f, 0.2f, 0.0f);
    PlayerEffects_playSoundAtBody(self, player_getCostume() == 3 ? D_00712088 : D_00712098);
}
