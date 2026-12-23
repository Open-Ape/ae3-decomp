#include "common.h"

namespace {
/* Offsets inferred from the accesses below and from the neighbouring states of this actor. */
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Effect { s32 duration, frame; s128 *position; };
struct Blade {
    u8 pad[0x88];
    s128 *source;
    u8 pad8C[0x3C];
    Handle handle;
    bool active;
    s128 position;
};
struct Playback { u8 pad[0x34]; f32 rate; };
struct Node { u8 pad[0x148]; Playback *playback; };
struct NodeHandle { u8 pad[8]; Node *node; };
struct Actor {
    u8 pad[0xE0];
    s128 facing;
    u8 padF0[0x2E0];
    u8 sound[0x90];
};
struct Timer {
    u8 pad[0x10];
    f32 elapsed;
    s32 frames;
};
struct Fighter {
    u8 pad[0x40];
    Timer timer;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Fighter *fighter;
    s32 (Action::*update)();
    u8 pad38[8];
    s128 direction;
    s64 serial;
    s32 level, lastTurn;
    u8 pad60[4];
    f32 time;
};
struct Request {
    s32 kind;
    f32 time;
    s32 count;
    Request(s32 k, f32 t, s32 n) : kind(k), time(t), count(n) {}
};

static inline s32 atLeast(s32 value, s32 low)
{
    s128 packed;
    /* matching device: packed word maximum over the low bound, then the signed low word. */
    asm("pmaxw %0,%1,%2" : "=r"(packed) : "r"(value), "r"(low));
    asm("sll %0,%1,0" : "=r"(value) : "r"(packed));
    return value;
}

static inline f32 atMost(f32 value, f32 high)
{
    f32 result;
    /* matching device: one-instruction minimum. */
    asm("min.s %0,%1,%2" : "=f"(result) : "f"(value), "f"(high));
    return result;
}
}

extern "C" {
extern f32 D_00635488, D_00697148;
extern Blade *D_00697154;
extern s64 D_006A2F28;
extern const char D_0070B6C0[], D_0070B7C0[];
extern s32 (Action::*const D_0070B7B8)();
s32 func_00351630(Timer *);
s32 func_003439A0(Actor *, s32);
void func_003451C0(Actor *, f32);
s128 func_003451A0(Actor *);
NodeHandle *func_00344D90(Actor *);
Name Octaword_fromText(const char *);
s128 func_0044BD3C(f32, f32, f32, f32);
void *func_00165518(void *, const Name &, s128, s128);
Effect *func_0016533C(Handle *);
void func_00349B2C(void *, const char *);
s32 func_00351218(Action *);
s32 func_0033F41C(Actor *, const Request &);
}

static inline s64 nextSerial() { return D_006A2F28++; }

/* Restarts the blade effect at the given size. */
static inline void startEffect(Blade *blade, f32 size)
{
    s128 *position = &blade->position;
    blade->active = false;
    *position = *blade->source;
    Handle handle;
    Name name = Octaword_fromText(D_0070B6C0);
    func_00165518(&handle, name, blade->position, func_0044BD3C(size, size, size, 0.0f));
    blade->handle = handle;
    func_0016533C(&blade->handle)->position = position;
    Effect *effect = func_0016533C(&blade->handle);
    effect->duration = 30;
    effect->frame = 0;
}

/* The charged spin: it speeds up while the button is held and is released when the timer allows it. */
extern "C" s32 func_0058B34C(Action *self)
{
    Actor *actor = self->actor;
    Timer *timer = &self->fighter->timer;
    self->time += D_00635488;
    self->level = atLeast(func_00351630(timer), 0);
    if (func_003439A0(actor, 2)) {
        func_003451C0(actor, 10.4719734f);
        self->direction = func_003451A0(actor);
    } else {
        self->direction = actor->facing;
    }
    f32 rate = atMost(timer->frames * 0.0333333313f, 2.0f) + 1.5f;
    func_00344D90(actor)->node->playback->rate = rate;
    s32 frames = timer->frames;
    if (self->lastTurn < frames && frames % 12 == 3) {
        self->lastTurn = frames;
        self->serial = nextSerial();
        startEffect(D_00697154, rate * 0.5f);
        func_00349B2C(actor->sound, D_0070B7C0);
    }
    if (self->level >= 2 || (timer->frames == 0 && self->time >= D_00697148) ||
        (self->level >= 0 && timer->elapsed >= D_00635488 * 10.0f)) {
        self->level++;
        self->update = D_0070B7B8;
        return func_00351218(self);
    }
    return func_0033F41C(actor, Request(16, -1.0f, 10));
}
