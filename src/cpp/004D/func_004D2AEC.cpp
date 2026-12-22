/* Sets up a pickup: name, position and kind, its model, and the start values of its animation. */
#include "m2c_ee_packed.h"

struct Packed {
    s128 q;
    Packed &operator=(const Packed &o) { q = o.q; return *this; }
};
struct Name { Packed lo, hi; };

/* A distinct type keeps the state store independent of the shared phase counter. */
enum FallState { RESTING, FALLING, LANDED };

/* Layout inferred from the update and drawing functions. */
struct Pickup {
    Name flag;
    bool used;
    u8 pad21[11];
    s32 kind, nextKind;
    u8 pad34[0x90 - 0x34];
    s32 delay, life, steps;
    u8 pad9C[4];
    s128 position;
    u8 padB0[0xD8 - 0xB0];
    f32 base;
    bool hit, tested;
    u8 padDE[0x120 - 0xDE];
    f32 height;
    u8 pad124[8];
    bool visible, animating;
    s32 frame;
    f32 elapsed;
    u8 pad138[8];
    s128 scale;
    f32 boost, timer, remaining, radius, opacity, shade;
    s32 ticks;
    f32 changeTime;
    FallState state;
    f32 bob, speed, gravity;
};

extern "C" {
extern s32 D_006478C8;    /* alternates between 0 and 1 */
extern f32 D_00647890[];  /* model height of each kind */
extern u8 D_00698E48[];   /* random number state */
s32 func_0036F508(void *, s32, s32);
void func_004D3474(Pickup *, s32);
void func_004D2AEC(Pickup *self, const Name *flag, s128 position, s32 kind);
}

void func_004D2AEC(Pickup *self, const Name *flag, s128 position, s32 kind)
{
    self->nextKind = self->kind = kind;
    self->flag = *flag;
    self->used = true;
    self->delay = func_0036F508(D_00698E48, 0, 8);
    self->life = 12;
    self->steps = 0;
    self->position = position;
    func_004D3474(self, kind);

    s32 offset = func_0036F508(D_00698E48, 0, 8);
    f32 zero = 0.0f;
    f32 one = 1.0f;
    self->state = RESTING;
    self->hit = false;
    self->visible = false;
    self->ticks = offset * 30 + D_006478C8;
    D_006478C8 ^= 1;
    self->radius = 5.0f;
    /* matching device: keep the model height in f0. */
    register f32 base asm("$f0") = D_00647890[kind];
    self->base = base;
    s128 scale = m2c_ee_vec4_bits(one, one, one, zero);
    self->opacity = one;
    /* matching device: split the uses of one, so its load is scheduled before the load of zero. */
    asm("" : "+f"(one) : "r"(scale));
    self->height = 3.0f;
    self->shade = one;
    self->scale = scale;
    self->changeTime = zero;
    self->bob = zero;
    self->speed = zero;
    self->gravity = zero;
    self->tested = false;
    self->animating = false;
    self->frame = 0;
    self->elapsed = zero;
    self->boost = zero;
    self->timer = zero;
}
