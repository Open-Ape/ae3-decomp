#include "common.h"

namespace {
/* Offsets inferred from the accesses below. */
typedef f32 (*Curve)(f32);
struct Random;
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
extern Random D_00698E48;
extern f32 D_00635488;
extern const State D_0070D568;
void *func_00334344(Actor *, s32);
void func_00351324(Action *, void *);
f32 func_0036F548(Random *, f32, f32);
f32 func_0057F658(f32);
s32 func_00351218(Action *);
}

/* Plays motion 3, picks a random end angle and duration, and starts the turn track. */
extern "C" s32 func_005964B8(Action *self)
{
    func_00351324(self, func_00334344(self->actor, 3));
    f32 end = func_0036F548(&D_00698E48, -0.698131621f, -1.39626324f);
    f32 duration = func_0036F548(&D_00698E48, D_00635488 * 20.0f, D_00635488 * 40.0f);
    self->track.duration = 0.0f;
    /* matching device: the reset duration and the start value share $f1. */
    register f32 reset asm("$f1") = self->track.duration;
    void *handler = D_0070D568.handler;
    self->track.curve = func_0057F658;
    f32 time;
    /* matching device: min.s as a single instruction (time = reset <? duration). */
    asm("min.s %0,%1,%2" : "=f"(time) : "f"(reset), "f"(duration));
    self->track.end = end;
    void *adjustment = D_0070D568.adjustment;
    self->track.time = time;
    register f32 start asm("$f1") = 2.09439468f;
    self->track.start = start;
    self->next.handler = handler;
    /* matching device: keeps the current value behind the start value. */
    asm("" : "+f"(start));
    self->next.adjustment = adjustment;
    self->track.value = start;
    self->track.duration = duration;
    return func_00351218(self);
}
