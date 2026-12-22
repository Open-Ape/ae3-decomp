#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the state transition, the sound calls and the motion fields. */
struct Handler { s32 fn, delta; };
/* The motion mode has its own type: the handler stores do not alias it. Names of the values are guesses. */
enum Mode { MODE_NONE, MODE_ONCE };
struct Clip { s128 data[3]; };
struct Actor {
    u8 pad[0x20];
    s128 pos;
    u8 pad30[0x5C - 0x30];
    f32 height;
    u8 pad60[0x240 - 0x60];
    s32 f240, f244;
    u8 pad248[4];
    f32 f24C, f250, f254;
    u8 pad258[0x3D0 - 0x258];
    u8 sound[0x48C - 0x3D0];
    s32 flags;
    u8 pad490[0x840 - 0x490];
    s32 f840, f844;
    u8 pad848[4];
    Mode mode;
    u8 pad850[0x8B8 - 0x850];
    s32 f8B8;
};
struct Self {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Handler next;
    s32 arg;
    u8 pad38[8];
    s32 timer;
};

extern "C" {
extern const Handler D_0070E548, D_0070E550, D_0070E558;
extern const char D_0070E560[], D_0070E580[], D_0070E590[];
extern f32 D_00635484;
void func_00344798(Actor *);
s32 func_00344480(Actor *);
s32 func_00343800(Actor *);
s128 func_0047DACC(s128, f32);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_00349C1C(void *, const char *, s128, s32);
void func_00349B2C(void *, const char *);
void func_00350FA8(Clip *, const char *);
void *func_00344DA0(Actor *);
void *func_0031AF8C(void *, Clip *, s32, f32);
s32 func_00351218(Self *);

s32 func_00598EF8(Self *self)
{
    Actor *actor = self->actor;
    actor->flags = 0x1000;
    actor->f840 = 0x13;
    func_00344798(actor);
    actor->f8B8 = 1;
    actor->f844 = 0;
    s32 split = func_00344480(actor);
    f32 speed;
    if (!func_00343800(actor)) {
        speed = 0.0f;
        self->arg = 0;
        Mode mode = actor->mode;
        self->timer = (s32)(D_00635484 * 12.499998f * 0.016666666f);
        if (mode == MODE_ONCE)
            actor->mode = MODE_NONE;
        self->next.fn = D_0070E548.fn;
        self->next.delta = D_0070E548.delta;
    } else if (split) {
        self->arg = 13;
        speed = 0.0f;
        Actor *owner = self->actor;
        f32 height = owner->height;
        u8 *sound = owner->sound;
        s128 pos = func_0047DACC(owner->pos, height);
        s128 offset = func_0044BD3C(speed, 25.0f, speed, speed);
        func_00349C1C(sound, D_0070E560, (s128)__builtin_mips5900_vadd(15, (Vec)pos, (Vec)offset, (Vec)offset), 0);
        func_00349B2C(sound, D_0070E580);
        Clip clip;
        func_00350FA8(&clip, D_0070E590);
        func_0031AF8C(func_00344DA0(actor), &clip, 4, 1.0f);
        self->next.fn = D_0070E550.fn;
        self->next.delta = D_0070E550.delta;
    } else {
        speed = -24.0f;
        s32 fn = D_0070E558.fn, delta = D_0070E558.delta;
        Mode mode = actor->mode;
        self->arg = mode;
        self->timer = (s32)(D_00635484 * 9.499998f * 0.016666666f);
        self->next.fn = fn;
        self->next.delta = delta;
    }
    actor->f250 = actor->f254 = actor->f24C = speed;
    actor->f240 = actor->f244 = 0;
    return func_00351218(self);
}
}
