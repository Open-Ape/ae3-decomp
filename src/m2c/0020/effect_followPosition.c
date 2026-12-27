#include "common.h"

typedef struct { s32 h0; s32 h4; s32 h8; } R;
extern f32 game_pictureRate;
R *EffectHandle_following(s32);

/* matching device: pmaxw clamp as asm (the compiler does not emit pmaxw for a scalar max) */
static inline u128 MaxW(s32 a, s32 b) { u128 r; __asm__("pmaxw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); return r; }
static inline s32 LowW(u128 v) { s32 r; __asm__("sll %0,%1,0" : "=r"(r) : "r"(v)); return r; }

/* Makes an effect such as a key's trail follow a position for the specified seconds, with no time limit for zero or
 * negative durations. */
void effect_followPosition(s32 a, s32 b, f32 t) {
    R *r = EffectHandle_following(b);
    r->h8 = a;
    if (t <= 0.0f) {
        r->h4 = 0;
        r->h0 = -1;
    } else {
        r->h4 = 0;
        r->h0 = LowW(MaxW((s32)(t * game_pictureRate), 1));
    }
}
