#include "common.h"

#define FIELD(type, base, off) (*(type *)((u8 *)(base) + (off)))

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

typedef int Lanes __attribute__((vector_size(16)));

static inline Lanes Pair(f32 x, f32 y)
{
    Lanes p;
    /* matching device: pack two scalar lanes without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Lanes zw = Pair(z, w);
    Lanes xy = Pair(x, y);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

typedef struct { u128 data[3]; } Params;
extern const char D_00712A08[];
f32 easeIn(f32);
s32 playerMotion_makeWhole(s32, s32);
void *PlayerBody_getMotionPlayer(void *);
void *MotionPlayer_queueMotion(void *, Params *, s32, f32);
void PlayerFace_setMood(void *, s32);
void PointTween_startFrom(void *, u128, u128, f32 (*)(f32), f32);

/* Plays the player's damage reaction and stretches the body vertically while shrinking its width and depth to zero
 * over 0.8 seconds. */
s32 CatchTarget_Player_onResult(u8 *self)
{
    Params params;
    FIELD(s32, self, 116) = 1;
    u8 *obj = FIELD(u8 *, self, 108);
    FIELD(u128, self, 16) = SetY(FIELD(u128, obj, 32), FIELD(f32, obj, 92));
    playerMotion_makeWhole((s32)&params, (s32)D_00712A08);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(obj), &params, 0, 1.0f);
    PlayerFace_setMood(obj + 744, 9);
    PointTween_startFrom(obj + 416, Pack(1, 1, 1, 0), Pack(0, 2, 0, 0), easeIn, 0.8f);
    return 2;
}
