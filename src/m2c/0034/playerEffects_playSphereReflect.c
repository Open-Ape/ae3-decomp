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
s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);
extern Name D_007120C0;

/* Shows the spark and plays the sound when something the player steers, such as the RC car, bounces off something hard. */
void playerEffects_playSphereReflect(s128 point, s128 axis)
{
    u16 handle[8];
    Name key;
    Octaword_fromText(&key, D_00712078);
    s128 scale = (s128)Pack(1, 1, 1, 0);
    effects_playAlong(handle, &key, point, scale, axis);
    ((u8 *)EffectHandle_playback(handle))[1] = 1;
    key = D_007120C0;
    sound_playAt(&key, point, 64, 64, 0, 0, 0, 1.0f);
}
