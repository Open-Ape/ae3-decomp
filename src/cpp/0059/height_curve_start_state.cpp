#include "common.h"

typedef f32 (*Ease)(f32);

enum Loop { LOOP_OFF, LOOP_ON };

struct Action;
typedef s32 (Action::*State)();

struct Clip {
    u8 pad00[0x40];
    s32 active;
};

struct Node {
    u8 pad000[0x140];
    Clip *clip;
};

struct Name {
    u8 text[0x30];
} __attribute__((aligned(16)));

struct Cue {
    s16 slot, voice;
};

struct Timer {
    s32 frames, elapsed;
};

struct Actor {
    u8 pad000[0x144];
    f32 time, duration;
    Ease shape;
    Loop looped;
    f32 value, from, to;
    u8 pad160[0x3D0 - 0x160];
    u8 sound[0xBC];
    s32 flags;
    u8 pad490[0x840 - 0x490];
    s32 mode;
};

struct Action {
    u8 pad00[0x20];
    Actor *actor;
    u8 pad24[8];
    s32 target;
    State state;
    s32 frames;
};

extern "C" {
extern const State D_0070D4C8;
extern const char D_0070D080[], D_0070D170[], D_0070D260[];
extern f32 D_00635484;
extern s32 D_00697178;
Timer *func_0016533C(Cue *);
Node *func_0031AF8C(void *, void *, s32, f32);
void func_0032DD38(s32, s32, s32, s32);
f32 func_003317FC(f32);
void func_0033C35C(s32, s32);
void *func_00344DA0(Actor *);
void func_00345520(Actor *, f32);
s32 func_003482C0(void *, Cue *, s32, const char *, f32);
s32 func_003497A8(void *, s32);
void func_00349B2C(void *, const char *);
void func_00350FA8(Name *, const char *);
void func_00351218(Action *);
void func_00595C08(Action *self);
}

/* matching device: compute the minimum with one min.s instruction. */
static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

void func_00595C08(Action *self)
{
    Name name;
    Cue cue;
    f32 zero, duration;
    s32 target;
    Actor *actor = self->actor;
    u8 *sound = actor->sound;

    actor->flags = 0x40;
    actor->mode = 0x13;
    func_00345520(actor, -234.0f);
    func_00350FA8(&name, D_0070D170);
    func_0031AF8C(func_00344DA0(actor), &name, 0, 1.0f)->clip->active = 1;
    self->frames = (s32)(D_00635484 * 40.499996f * 0.016666666f);
    func_00345520(actor, -156.0f);
    zero = 0.0f;
    actor->value = zero;
    actor->from = zero;
    duration = 0.6f;
    actor->duration = duration;
    actor->time = zero;
    actor->looped = LOOP_ON;
    actor->time = Min(zero, duration);
    target = D_00697178;
    actor->shape = func_003317FC;
    actor->to = 18.849552f;
    func_0033C35C(target, 0);
    func_00349B2C(sound, D_0070D260);
#ifdef VERSION_SCPS_15096
    func_003497A8(sound, 0x2D);
#else
    func_003497A8(sound, 0x2E);
#endif
    cue.slot = -1;
    cue.voice = -1;
    func_003482C0(sound, &cue, 1, D_0070D080, 1.0f);
    Timer *timer = func_0016533C(&cue);
    timer->elapsed = 0;
    timer->frames = 0x1E;
    for (s32 i = 0; i < 2; i++)
        func_0032DD38(self->target, i, 0, 0);
    self->state = D_0070D4C8;
    func_00351218(self);
}
