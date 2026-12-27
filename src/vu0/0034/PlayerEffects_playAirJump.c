/* matching device: folder enables the VU0 vector registers. */
#include "common.h"

typedef struct { u128 lo, hi; } Name;
typedef float Vec __attribute__((vector_size(16)));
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
typedef struct Body {
    u8 pad[32];
    u128 pos;
    u8 pad30[44];
    f32 y;
} Body;
void Octaword_fromText(Name *, const char *);
void effects_playAt(u16 *, const Name *, u128);
void *EffectHandle_playback(u16 *);
extern const char D_00711D50[];

/* Plays the second jump effect at a given height above the player on a bounce or another jump in midair. */
void PlayerEffects_playAirJump(Body **self, f32 offset)
{
    /* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
    register Vec z asm("vf0");
    u16 handle[8];
    Name key;
    Body *p = *self;
    Vec pos = (Vec)SetY(p->pos, p->y);
    /* The subtraction writes X, Z and W. The next instruction supplies Y. */
    Vec up;
    up = __builtin_mips5900_vsub(13, z, z, up);
    up = __builtin_mips5900_vaddbc(2, z, z, 8, up);
    up = __builtin_mips5900_vmulf(15, up, offset, up);
    Vec value = __builtin_mips5900_vadd(15, pos, up, pos);
    Octaword_fromText(&key, D_00711D50);
    effects_playAt(handle, &key, (u128)value);
    ((u8 *)EffectHandle_playback(handle))[1] = 1;
}
