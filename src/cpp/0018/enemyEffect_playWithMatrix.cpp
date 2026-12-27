#include "common.h"

struct Pair {
    u128 a, b;
};

struct Handle {
    char id[4];
};

struct Rec {
    s32 kind;
    s32 value;
    u8 pad8[0xC];
    s32 unk14;
};

extern "C" {
s32 EffectHandle_isAlive(Handle *h) throw();
Rec *EffectHandle_following(Handle *h) throw();
void EffectHandle_stop(Handle *h, s32 v) throw();
}
extern "C" Handle *effects_playWithMatrix(Handle *, Pair *, void *) throw();

/* Stops any previous effect, starts a replacement at the supplied transform and saves its stop mode if playback
 * succeeds. */
extern "C" s32 enemyEffect_playWithMatrix(Handle *h, Pair *p, void *a, s32 v)
{
    if (EffectHandle_isAlive(h)) {
        EffectHandle_stop(h, EffectHandle_following(h)->value);
    }
    Handle result;
    Pair arg(*p);
    effects_playWithMatrix(&result, &arg, a);
    *h = result;
    if (!EffectHandle_isAlive(h)) {
        return 0;
    }
    Rec *r = EffectHandle_following(h);
    r->value = v;
    r->kind = 2;
    r->unk14 = 0;
    return 1;
}
