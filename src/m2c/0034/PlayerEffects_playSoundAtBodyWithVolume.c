#include "common.h"

typedef struct {
    u128 a, b;
} Name;

typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

void Octaword_fromText(Name *, const char *);
s32 sound_playAt(Name *, u128, s32, s32, s32, s32, s32, f32);

/* the game's lane-insert helper (see vu0Random_reset): v with lane y replaced */
static inline v4si SetY(v4si v, s32 y)
{
    v4si t;
    __asm__("pextlw %0,%1,%2" : "=r"(t) : "r"(y), "r"(v));
    return (v4si)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)t);
}

typedef struct {
    u8 pad[0x20];
    v4si pos;
    u8 pad30[0x2C];
    s32 f5C;
} Body;

/* Plays a sound at the place where the player is, with a volume from 0 to 1. */
void PlayerEffects_playSoundAtBodyWithVolume(Body **self, const char *text, f32 alpha)
{
    Body *b = *self;
    v4si pos = SetY(b->pos, b->f5C);
    Name name;
    Octaword_fromText(&name, text);
    sound_playAt(&name, (u128)pos, 0x40, 0x40, 0, 0, 0, alpha);
}
