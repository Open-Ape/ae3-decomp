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

#ifdef VERSION_SCPS_15096
/* A random number from 0 up to 1, drawn from the VU0 generator. */
static inline f32 random_unit()
{
    typedef float Lanes __attribute__((vector_size(16)));
    /* matching device: vf0 supplies the constant 1. */
    register Lanes one asm("vf0");
    Lanes drawn;
    f32 value;
    /* matching device: draw with an asm statement, so that the subtraction follows directly. The number is read as
       well as written, which keeps its register free of the values before it. */
    __asm__ volatile("vrnext.x %0,R" : "+j"(drawn));
    drawn = __builtin_mips5900_vsubbc(1, drawn, one, 8, drawn);
    /* matching device: read the low vector word as a float. */
    __asm__("sll %0,%1,0" : "=r"(value) : "r"(drawn));
    return value;
}

static inline f32 random_between(f32 low, f32 high)
{
    f32 unit = random_unit();
    return low + (high - low) * unit;
}

static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    /* matching device: min.s as a single instruction. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
#endif

/* Plays motion 3, picks a random end angle and duration, and starts the turn track. */
extern "C" s32 func_005964B8(Action *self)
{
    func_00351324(self, func_00334344(self->actor, 3));
#ifdef VERSION_SCPS_15096
    f32 end = random_between(-0.698131621f, -1.39626324f);
    f32 duration = random_between(D_00635488 * 20.0f, D_00635488 * 40.0f);
    self->track.duration = 0.0f;
    self->track.time = self->track.duration;
    self->track.start = self->track.end = self->track.value = 2.09439468f;
    self->track.end = end;
    self->track.duration = duration;
    self->track.time = Min(self->track.time, duration);
    self->track.curve = func_0057F658;
    self->next.handler = D_0070D568.handler;
    self->next.adjustment = D_0070D568.adjustment;
#else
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
#endif
    return func_00351218(self);
}
