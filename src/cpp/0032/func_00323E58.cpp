#include "common.h"

struct Actor {
    u8 pad[0x470];
    s32 flags;
    u8 pad2[4];
    u8 busy;
    u8 pad3[5];
    u8 blocked;
    u8 pad4[13];
    s32 status;
    u8 pad5[0x3B0];
    s32 state;
};

struct State {
    s32 pad;
    Actor *actor;
    u8 pad2[16];
    f32 time;
    u8 pad3[8];
    f32 wait;
};

extern "C" s32 func_0034378C(void *);
extern "C" s32 func_003439A0(Actor *, int);

static inline bool isReady(State *self, Actor *actor, f32 time)
{
    return time > 0.0f && self->wait == 0.0f &&
           !(actor->status & 0x8000) && (actor->flags & 4);
}

extern "C" s32 func_00323E58(State *self)
{
    f32 time = self->time;
    Actor *actor = self->actor;

    if (time <= 0.0f && !(actor->status & 0x8000) && !actor->blocked && !actor->busy)
        return true;

    if (!isReady(self, actor, time))
        return false;
    if (func_003439A0(actor, 7))
        return true;
    if (actor->status & 0x1000)
        return false;
    if (!func_003439A0(actor, 14))
        return false;

    s32 state = actor->state;
    if (func_0034378C(actor) || state == 21 || state == 22 || state == 34)
        return true;
    return false;
}
