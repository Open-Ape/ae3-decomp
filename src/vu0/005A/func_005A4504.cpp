#include "common.h"
#include "random_range.h"

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
typedef f32 (*Curve)(f32);
struct Track {
    f32 time, duration;
    Curve curve;
    f32 current, start, end;
};
struct Actor {
    u8 pad[0x2E8];
    u8 controller[0x3D0 - 0x2E8];
    u8 sound[0x48C - 0x3D0];
    s32 flags;
    u8 pad490[0x820 - 0x490];
    s32 f820, f824, f828;
    u8 pad82C[0x840 - 0x82C];
    s32 mode;
    u8 pad844[0x8B8 - 0x844];
    s32 count;
    u8 pad8BC[4];
    f32 rate;
};
struct Action;
typedef void (Action::*State)();
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    State next;
    Track rise, turn;
    bool started, falling;
    u8 pad66[2];
    f32 speed;
#ifdef VERSION_SCPS_15096
    /* The Japanese version counts the frames. */
    s32 effectFrame, elapsed;
    bool announced;
#else
    bool announced;
    f32 elapsed; /* in seconds */
    s32 effectDelay, sparkDelay, step;
#endif
};

extern "C" {
extern const State D_0070FD48;
extern const char D_0070FC98[];
extern f32 D_00635484;
void func_00332428(void *, s32);
void func_00349B50(void *, const char *);
f32 func_003317FC(f32);
void func_00168838(f32, f32);
void func_00168888(f32, f32);
void func_0016887C(s64);
void func_0020C0F8(f32, f32, f32, f32);
s32 func_00351218(Action *);
}

/* matching device: compute the minimum of two constants at run time. */
static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* Holds a track at one value, then starts it towards another.
   matching device: a macro, so that every field keeps its offset from the action. */
#define START_TRACK(track, from, to, length) \
    do { \
        (track).time = (track).duration = 0.0f; \
        (track).start = (track).end = (track).current = (from); \
        (track).end = (to); \
        (track).duration = (length); \
        (track).time = Min((track).time, (length)); \
        (track).curve = func_003317FC; \
    } while (0)

/* Converts a count of 60 Hz frames to the current rate, rounded. */
static inline s32 Frames(s32 count)
{
    return (s32)(((f32)count + 0.499999f) * D_00635484 * 0.016666666f);
}

/* Sets the actor up for the jump and starts its rise and turn tracks. */
extern "C" s32 func_005A4504(Action *self)
{
    Actor *actor = self->actor;
    actor->flags = 0xD370;
    actor->f828 = 2;
    actor->f824 = 2;
    actor->mode = 0x13;
    actor->f820 = 0;
    func_00332428(actor->controller, 1);
    actor->count = 3;
    actor->rate = 1.0f;
    void *sound = actor->sound;
    func_00349B50(sound, D_0070FC98);
    self->speed = 50.0f;
#ifdef VERSION_SCPS_15096
    self->effectFrame = func_0036F508(&D_00698E48, 0, 2) ? 75 : 120;
#else
    self->effectDelay = Frames(func_0036F508(&D_00698E48, 0, 2) ? 75 : 120);
    self->sparkDelay = Frames(12);
#endif
    START_TRACK(self->rise, 100.0f, 30.0f, 0.75f);
    f32 from = randomRange(-1.0471973f, 1.0471973f);
    f32 to = randomRange(-0.1745329f, 0.1745329f);
    START_TRACK(self->turn, from, to, 0.75f);
    func_00168838(0.5f, 0.6f);
    func_00168888(1.18f, 1.22f);
    func_0016887C(0x80808080);
    func_0020C0F8(0.5f, 4.0f, 1.5f, 0.0f);
    self->next = D_0070FD48;
    return func_00351218(self);
}
