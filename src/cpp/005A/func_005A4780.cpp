#include "common.h"

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct Track {
    f32 time, duration;
    f32 (*curve)(f32);
    f32 current, start, end;
};
struct Body {
    u8 data[0x10];
};
struct Actor {
    u8 pad[0x10];
    Body body;
    u8 pad20[0x240 - 0x20];
    f32 climbTime, climbDuration;
    u8 pad248[4];
    f32 climb, climbStart, climbEnd;
    u8 pad258[0x3D0 - 0x258];
    u8 sound[0x84C - 0x3D0];
    s32 active;
};
struct Action;
typedef void (Action::*State)();
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    State next;
    Track rise, turn;
    u8 pad64;
    bool falling;
};
struct Clip {
    u8 data[0x30];
};
struct Part {
    u8 pad[0x40];
    s32 enabled;
};
struct Node {
    u8 pad[0x140];
    Part *part;
};

extern "C" {
extern const State D_0070FD98;
extern const char D_0070FDA0[], D_0070FDB0[];
s32 func_00343800(Actor *);
const char *func_0034367C(Actor *, const char *, s32);
void func_00350FA8(Clip *, const char *);
void *func_00344DA0(Actor *);
Node *func_0031AF8C(void *, Clip *, s32, f32);
void func_0033CBF0(Actor *, s32);
void func_00348C24(void *, s32);
void func_00349B50(void *, const char *);
void func_0020C0F8(f32, f32, f32, f32);
void func_00356708(Body *, f32, f32);
void func_00331948(Track *);
f32 func_003318A0(Track *, f32);
s32 func_00351218(Action *);
}

/* Lets the actor drop until it lands, then waits for the rise track to finish. */
extern "C" s32 func_005A4780(Action *self)
{
    Actor *actor = self->actor;
    Track *rise = &self->rise;
    Body *body = &actor->body;
    if (self->falling) {
        f32 climb = actor->climb + -8.0f;
        actor->climb = climb;
        actor->climbEnd = climb;
        actor->climbStart = climb;
        actor->climbDuration = 0.0f;
        actor->climbTime = 0.0f;
        if (!func_00343800(actor)) {
            f32 zero = 0.0f;
            Clip clip;
            func_00350FA8(&clip, func_0034367C(actor, D_0070FDA0, -1));
            void *sound = actor->sound;
            func_0031AF8C(func_00344DA0(actor), &clip, 0, 0.2f)->part->enabled = 1;
            func_0033CBF0(actor, 4);
            func_00348C24(sound, 3);
            func_00349B50(sound, D_0070FDB0);
            func_0020C0F8(0.5f, 4.0f, 0.7f, zero);
            func_00356708(body, 10.471973f, zero);
            actor->climb = zero;
            actor->climbEnd = zero;
            actor->climbStart = zero;
            actor->climbDuration = zero;
            actor->climbTime = zero;
            actor->active = 0;
            self->falling = false;
        }
    }
    func_00331948(rise);
    func_00331948(&self->turn);
    if (func_003318A0(rise, self->rise.time) >= 1.0f) {
        self->next = D_0070FD98;
        return func_00351218(self);
    }
    return 0;
}
