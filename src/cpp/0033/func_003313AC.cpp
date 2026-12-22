#include "common.h"

/* Layouts and names are inferred from the calls and the field accesses. */
struct EffectKey {
    u8 bytes[0x30];
};

struct Playback {
    u8 pad0[0x40];
    s32 enabled;
};

struct PlaybackNode {
    u8 pad0[0x140];
    Playback *playback;
};

struct PartC {
    u8 pad0[8];
    s32 id;
};

struct PartB {
    s32 unk0;
    PartC *part;
};

struct PartA {
    s32 unk0;
    PartB *part;
};

struct Motion {
    u8 pad0[0x148];
    s32 id;
};

struct MotionOwner {
    u8 pad0[8];
    Motion *motion;
};

struct Actor {
    u8 pad0[0x2E4];
    PartA *part;
    u8 effects[0x154];
    bool active;
    u8 pad43D[0x4F];
    s32 flags;
    u8 pad490[0x3B4];
    s32 variant;
};

struct Progress {
    u8 pad0[0x10];
    s32 step;
};

struct Action {
    typedef s32 (Action::*Step)();

    u8 pad0[0x20];
    Actor *actor;
    u8 pad24[8];
    s32 signal;
    u8 pad30[8];
    Progress *progress;
    Step *steps;

    Action *self() { return this; }
};

extern "C" {
void func_003243D0(s32, s32);
s32 func_00330C60(Progress *, s32);
MotionOwner *func_00344D90(Actor *);
s32 func_00351498(s32, s32, const char *);
s32 func_00350FA8(EffectKey *, const char *);
void *func_0031B15C(s32);
PlaybackNode *func_0031AF8C(void *, EffectKey *, s32, f32);
void func_0033CBF0(Actor *, s32);
void func_00332428(void *, s32);
s32 func_0033F318(Actor *, s32, s32);
s32 func_003313AC(Action *);
}

s32 func_003313AC(Action *action)
{
    Actor *actor = action->actor;

    func_003243D0(action->signal, 1);
    if (func_00330C60(action->progress, 1) && actor->active) {
        if (func_00351498(func_00344D90(actor)->motion->id, 9, "std")) {
            EffectKey key;
            func_00350FA8(&key, actor->variant == 0 ? "std_s_chang1" : "std_s_chang3");
            PlaybackNode *node = func_0031AF8C(func_0031B15C(actor->part->part->part->id), &key, 0, 2.0f);
            node->playback->enabled = 1;
            func_0033CBF0(actor, 5);
            func_00332428(actor->effects, 0);
        } else if (actor->flags & 0x400) {
            return func_0033F318(actor, 6, 1);
        }
    }

    if (!(actor->flags & 0x1000)) {
        Action::Step step = action->steps[action->progress->step];
        /* matching device: the call goes through self(), so the adjusted object address is computed only once. */
        s32 result = (action->self()->*step)();
        if (result)
            return result;
    }
    return 0;
}
