#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register v4sf unit asm("vf0");

struct Name {
    s128 lo, hi;
};
struct Handle {
    s16 id, generation;
};

extern "C" {
extern u8 gameRandom[];
extern const Name D_006E0990, D_006E09B0;
f32 Random_float(void *, f32, f32);
Name Octaword_fromText(const char *);
void *effects_playAlong(Handle *, const Name *, s128, s128, s128);
s32 sound_playAt(const Name *, s128, s32, s32, s32, s32, s32, f32);
void screen_flashWhite();
void cameras_shake(f32, f32, f32, f32);
void screenDarkness_start(f32, f32);
void screenGhost_start(f32, f32);
void screenGhost_setRandomScale(f32, f32);
void playWeakPointHit(s128, s128, f32, f32);
}

static inline v4sf makeVec(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pair the float words before packing all four lanes. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (v4sf)__builtin_mips5900_ppacw(zw, xy);
}

static inline s128 add(v4sf a, v4sf b)
{
    v4sf r;
    r = __builtin_mips5900_vadd(15, a, b, r);
    return (s128)r;
}

static inline s128 scale(v4sf v, f32 k)
{
    v4sf r;
    r = __builtin_mips5900_vmulf(15, v, k, r);
    return (s128)r;
}

static inline s128 negate(v4sf v)
{
    v4sf r;
    r = __builtin_mips5900_vsub(15, unit, unit, r);
    r = __builtin_mips5900_vsub(15, r, v, r);
    return (s128)r;
}

/* Spawns the hit effect and its sounds; a strong hit also shakes and blurs the view. */
void playWeakPointHit(s128 position, s128 direction, f32 power, f32 size)
{
    bool strong = true;
    {
        v4sf offset = makeVec(0.0f, Random_float(gameRandom, 5.0f, 9.0f), 0.0f, 0.0f);
        Handle effect;
        Name name = Octaword_fromText("fx_com_weak_hit");
        s128 at = add((v4sf)position, offset);
        s128 scaling = scale(makeVec(1.0f, 1.0f, 1.0f, 0.0f), size);
        effects_playAlong(&effect, &name, at, scaling, negate((v4sf)direction));
    }
    if (!(size >= 1.5f))
        strong = false;
    {
        Name name = D_006E0990;
        sound_playAt(&name, position, 64, 64, 0, 0, 0, 0.8f);
    }
    {
        Name name = D_006E09B0;
        sound_playAt(&name, position, 64, 64, 0, 0, 0, strong ? 1.0f : 0.6f);
    }
    if (strong) {
        if (power >= 5.0f)
            screen_flashWhite();
        cameras_shake(power * 0.02f, 3.0f, 0.5f, 0.0f);
        screenDarkness_start(0.15f, 0.2f);
        screenGhost_start(0.2f, 0.4f);
        screenGhost_setRandomScale(1.02f, 1.03f);
    }
}
