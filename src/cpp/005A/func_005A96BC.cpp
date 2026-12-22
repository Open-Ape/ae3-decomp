#include "common.h"
#include "m2c_ee_packed.h"

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct Actor {
    u8 pad[0x200];
    f32 velocityTime, velocityDuration;
    u8 pad208[8];
    s128 velocity, velocityStart, velocityEnd;
    f32 climbTime, climbDuration;
    u8 pad248[4];
    f32 climb, climbStart, climbEnd;
    u8 pad258[0x3D0 - 0x258];
    u8 sound[0x84C - 0x3D0];
    s32 active;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0x40 - 0x24];
    s32 period, delay;
    bool rising;
};

extern "C" {
extern f32 D_00635484;
extern const char D_007108A8[];
s128 func_0047DACC(s128, f32);
f32 func_0044C3A8(s128);
void func_00349B50(void *, const char *);
s32 func_00350970();
}

/* Converts a count of 60 Hz frames to the current rate, rounded. */
static inline s32 Frames(s16 count)
{
    return (s32)(((f32)count + 0.499999f) * D_00635484 * 0.016666666f);
}

/* Starts the rise: a constant upward velocity and the two timers. */
extern "C" void func_005A96BC(Action *self)
{
    Actor *actor = self->actor;
    s128 velocity = m2c_ee_vec4_bits(0.0f, 50.0f, 0.0f, 0.0f);
    s128 flat = func_0047DACC(velocity, 0.0f);
    actor->velocity = flat;
    actor->velocityEnd = flat;
    actor->velocityStart = flat;
    actor->velocityDuration = 0.0f;
    actor->velocityTime = 0.0f;
    f32 climb = func_0044C3A8(velocity);
    actor->climb = climb;
    actor->climbEnd = climb;
    actor->climbStart = climb;
    actor->climbDuration = 0.0f;
    actor->climbTime = 0.0f;
    self->rising = true;
    actor->active = 9;
    func_00349B50(actor->sound, D_007108A8);
    self->period = (s32)(D_00635484 * 78.49999f * 0.016666666f);
    s32 count = 60;
    if (!func_00350970())
        count = 67;
    self->delay = Frames(count);
}
