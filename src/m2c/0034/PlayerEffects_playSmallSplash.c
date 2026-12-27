#include "common.h"

typedef s128 Name[2];
typedef int Words __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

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

static inline u128 SetY(u128 value, f32 y)
{
    Words low;
    /* matching device: insert the new Y lane while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(value));
    Double hi = __builtin_mips5900_pcpyud((Double)value, (Double)value);
    return (u128)__builtin_mips5900_pcpyld(hi, (Double)low);
}

#define FIELD(type, base, off) (*(type *)((u8 *)(base) + (off)))

void Octaword_fromText(Name *, const char *);
void *effects_playScaled(void *, s128 *, s128, s128);
void *EffectHandle_playback(u16 *);
extern const char D_00711E90[];

/* Shows a smaller splash at the surface, when the player dives, comes up or leaves the water. */
void PlayerEffects_playSmallSplash(u8 **self)
{
    f32 scale = 0.35f;
    u16 handle[8];
    Name key;
    u8 *p = *self;
    u128 point = SetY(FIELD(u128, p, 0x20), FIELD(f32, p, 0x5C));
    point = SetY(point, FIELD(f32, p, 0x344) - 5.0f);
    Octaword_fromText(&key, D_00711E90);
    effects_playScaled(handle, key, (s128)point, (s128)Pack(scale, 0.7f, scale, 0));
    ((u8 *)EffectHandle_playback(handle))[1] = 1;
}
