/* A function of effect_file.cpp in a file of its own: it does not match in C++ yet. */
#include "game/effects/effect_file.h"

typedef int Words __attribute__((vector_size(16)));

/* Four floats as a vector. */
static inline Words makeVec(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: packs the words of two floats without memory in between. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: the same for the other two. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* EffectHandle and the beginning of RunningEffect::Playback (game/effects/emitter.h, for C++). */
typedef struct { u16 slot, serial; } EffectHandle;
typedef struct { u8 state, movesInPause; } Playback;
typedef struct { s128 low, high; } LongName;
enum { EFFECT_ON_SCREEN = 1 };

extern char D_006CDDE0[];       /* "fx_com_concentrate" */
void Octaword_fromText(LongName *, const char *);
void *effects_playAlong(void *out, s128 *name, s128 position, s128 scale, s128 direction);
void EffectHandle_setLayer(u16 *, s32 layer, f32);
void *EffectHandle_playback(u16 *);

/* Plays the effect over the whole picture, also while the other effects stand still. */
void effects_playFocusLines(void)
{
    EffectHandle handle;
    LongName name;
    f32 zero;

    Octaword_fromText(&name, D_006CDDE0);
    zero = 0.0f;
    {
        /* matching device: the constants that the three vectors share stay in t5 to t7. */
        register f32 size asm("t5") = 0x1.6F0068p-12f;      /* 0.00035 */
        /* matching device: 0.1 in t6: just in front of the fixed camera. */
        register f32 depth asm("t6") = 0.1f;
        asm("" : "+r"(depth));
        /* matching device: 1 in t7 for two of the vectors. */
        register f32 one asm("t7") = 1.0f;
        asm("" : "+r"(one));
        Words position = makeVec(zero, zero, depth, one);
        Words scale = makeVec(size, size, size, zero);
        Words direction = makeVec(zero, zero, one, zero);
        effects_playAlong(&handle, &name.low, (s128)position, (s128)scale, (s128)direction);
    }
    EffectHandle_setLayer(&handle.slot, EFFECT_ON_SCREEN, zero);
    ((Playback *)EffectHandle_playback(&handle.slot))->movesInPause = 1;
}
