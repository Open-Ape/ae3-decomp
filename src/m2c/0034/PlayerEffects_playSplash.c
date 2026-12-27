#include "common.h"

typedef struct { u128 lo, hi; } Name;
typedef int Words __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

static inline u128 SetY(u128 value, f32 y)
{
    Words low;
    /* matching device: insert the new Y lane while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(value));
    Double hi = __builtin_mips5900_pcpyud((Double)value, (Double)value);
    return (u128)__builtin_mips5900_pcpyld(hi, (Double)low);
}

/* Position and height are inferred from the Y lane replacement. */
typedef struct {
    u8 pad[32];
    u128 pos;
    u8 pad30[44];
    f32 y;
    u8 pad60[740];
    f32 height;
    u8 pad348[136];
    void *field3D0;
} Body;
void Octaword_fromText(Name *, const char *);
void effects_playAt(u16 *, const Name *, u128);
void *EffectHandle_playback(u16 *);
void PlayerEffects_playSoundAtBody(void *, const char *);
extern const char D_00711E50[], D_00711E68[], D_00711E78[];

/* Plays a splash and two sounds at water entry, both when the player starts swimming and during the death sequence. */
void PlayerEffects_playSplash(Body **self)
{
    u16 handle[8];
    Name key;
    Body *p = *self;
    f32 height = p->height;
    void *target = &p->field3D0;
    Octaword_fromText(&key, D_00711E50);
    u128 pos = SetY(p->pos, p->y);
    effects_playAt(handle, &key, SetY(pos, height));
    ((u8 *)EffectHandle_playback(handle))[1] = 1;
    PlayerEffects_playSoundAtBody(target, D_00711E68);
    PlayerEffects_playSoundAtBody(target, D_00711E78);
}
