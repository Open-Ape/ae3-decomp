#include "common.h"
#include "random_range.h"

namespace {
/* Offsets inferred from the accesses below. */
typedef f32 (*Curve)(f32);
struct Actor;
struct State { void *handler, *adjustment; };
struct Track {
    f32 time, duration;
    Curve curve;
    f32 value, start, end;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0xC];
    State next;
    Track track;
};
}

extern "C" {
extern f32 D_00635488;
extern const State D_0070D568;
void *func_00334344(Actor *, s32);
void func_00351324(Action *, void *);
f32 func_0057F658(f32);
s32 func_00351218(Action *);
}

static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    /* matching device: min.s as a single instruction. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* Plays motion 3, picks a random end angle and duration, and starts the turn track. */
extern "C" s32 func_005964B8(Action *self)
{
    func_00351324(self, func_00334344(self->actor, 3));
    f32 end = randomRange(-0.698131621f, -1.39626324f);
    f32 duration = randomRange(D_00635488 * 20.0f, D_00635488 * 40.0f);
    self->track.duration = 0.0f;
    self->track.time = self->track.duration;
    self->track.start = self->track.end = self->track.value = 2.09439468f;
    self->track.end = end;
    self->track.duration = duration;
    self->track.time = Min(self->track.time, duration);
    self->track.curve = func_0057F658;
    self->next.handler = D_0070D568.handler;
    self->next.adjustment = D_0070D568.adjustment;
    return func_00351218(self);
}
