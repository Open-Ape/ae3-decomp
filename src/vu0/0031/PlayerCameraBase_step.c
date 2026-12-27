/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the instruction schedule. */
#include "common.h"
#include "m2c_macros.h"
#include "game/movies/PlayerCameraBase.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

static inline s128 SetY(s128 p, s32 y)
{
    s128 lo;
    /* matching device: replace Y and retain the X lane of p. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    Pair hi = __builtin_mips5900_pcpyud((Pair)p, (Pair)p);
    return (s128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline s128 SetW(s128 p)
{
    Words hi;
    /* matching device: combine Z with the homogeneous coordinate. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(1.0f), "r"(p));
    hi = __builtin_mips5900_prot3w(hi);
    return (s128)__builtin_mips5900_pcpyld((Pair)hi, (Pair)p);
}

typedef float Vec __attribute__((vector_size(16)));

extern u8 D_00635548;
extern f32 game_pictureTime;
extern f32 D_006E0328;
void PlayerCameraBase_measureTarget(void *);
s128 VectorTween_update(void *);
f32 Tween_update(void *);
void PlayerCameraBase_rememberTargetMovement(void *);

/* Unless a debug pause or the camera's own check blocks the frame, updates the view and records the target's movement
 * for the next frame. */
void PlayerCameraBase_step(PlayerCameraBase *self)
{
    if (D_00635548 || M2C_FIELD(*(void **)self, s32 (**)(void *), 0x1C)(self))
        return;

    PlayerCameraBase_measureTarget(self);
    M2C_FIELD(*(void **)self, void (**)(void *), 0x28)(self);
    VectorTween_update(&self->unknown_1C0);
    Tween_update(&self->unknown_200);
    VectorTween_update(&self->unknown_100);
    Tween_update(&self->unknown_140);
    Tween_update(&self->unknown_274);
    Tween_update(&self->unknown_28C);

    Vec delta = *(Vec *)&self->step;
    s128 a0 = self->unknown_40;
    Vec a = (Vec)SetW(a0);
    /* matching device: use t6 for the input to the second W pack. */
    register s128 b0 asm("t6") = self->unknown_30;
    Vec b = (Vec)SetW(b0);
    /* matching device: load the height in f0 so the addition can overwrite it. */
    register f32 height asm("$f0") = D_006E0328;
    f32 value = self->unknown_298;
    /* matching device: reuse t6 for the first point after the W pack. */
    register s128 origP asm("t6") = self->unknown_1D0;
    /* matching device: retain the second point in t7 while replacing Y. */
    register s128 origQ asm("t7") = self->unknown_110;

    /* matching device: hold the low Y word in t3 through the two packs. */
    register s32 py asm("t3") = self->unknown_20C;
    s32 qy = self->unknown_14C;
    s128 p = SetY(origP, py);
    s128 q = SetY(origQ, qy);
    self->unknown_84 = height + value;
    self->unknown_80 = self->unknown_268;
    self->unknown_60 = q;
    self->unknown_70 = p;
    *(Vec *)&self->unknown_30 = __builtin_mips5900_vadd(15, b, delta, b);
    *(Vec *)&self->unknown_40 = __builtin_mips5900_vadd(15, a, delta, a);
    PlayerCameraBase_rememberTargetMovement(self);
    self->unknown_3A0 += game_pictureTime;
}
