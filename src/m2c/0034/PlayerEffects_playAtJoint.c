#include "common.h"

typedef struct { s128 lo, hi; } Name;
typedef struct {
    s32 duration, frame;
    void *p0, *p1;
} Effect;

void *EffectHandle_playback(void *);
void *EffectHandle_following(void *);
void *effects_playScaled(void *, Name *, s128, s128);
void Octaword_fromText(Name *, const char *);

typedef int v4si __attribute__((vector_size(16)));

static inline s128 scaleVector(f32 v)
{
    v4si xy, zw;
    /* matching device: pack the two equal low lanes. */
    __asm__("ppacw %0,%1,%1" : "=r"(xy) : "r"(v));
    /* matching device: the upper pair holds the scale and a zero fourth lane. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(v));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

typedef struct { s16 lo, hi; } Handle;

static inline void copyHandle(Handle *dst, const Handle *src)
{
    /* matching device: keep the copy in t4. */
    register s32 word asm("t4");
    /* matching device: the handle can start on any halfword. */
    __asm__("lwl %0,%1\n\tlwr %0,%2"
            : "=r"(word) : "m"(((const u8 *)src)[3]), "m"(*src));
    /* matching device: store both halfwords without assuming word alignment. */
    __asm__("swl %2,%0\n\tswr %2,%1"
            : "=m"(((u8 *)dst)[3]), "=m"(*dst) : "r"(word));
}

/* Starts an effect at one of the player's joints, in a given size, and lets it follow the joint; the handle is
 * returned if the caller wants it. */
void PlayerEffects_playAtJoint(u8 **self, Handle *out, s32 slot, const char *text, f32 scale)
{
    Handle handle;
    Name key;
    u8 *base = *self + slot * 64;
    Effect *effect;
    s128 *position;

    Octaword_fromText(&key, text);
    position = (s128 *)(base + 0x4C0);
    effects_playScaled(&handle, &key, *position, scaleVector(scale));
    effect = EffectHandle_following(&handle);
    effect->duration = -1;
    effect->frame = 0;
    ((Effect *)EffectHandle_following(&handle))->p0 = position;
    ((u8 *)EffectHandle_playback(&handle))[1] = 1;
    if (out)
        copyHandle(out, &handle);
}
