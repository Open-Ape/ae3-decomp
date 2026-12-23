#include "common.h"

namespace {

/* Layouts are inferred from the vehicle interface, the clip names and the playback calls. */
struct Name { s128 lo, hi; };
struct Playback { f32 frame, limit, speed; };
struct Clip { s128 data[3]; };
struct Effect { u8 pad[0x4D]; u8 visible; u8 pad4E[6]; s32 mode; };
struct Skeleton { u8 pad[0x20]; Effect *effect; };
struct Part { u8 pad[0xC]; Skeleton *skeleton; };
struct Handle { u8 pad[8]; void *node; };
struct Actor {
    u8 pad[0x2E4];
    Part *part;
    u8 pad2E8[0x48C - 0x2E8];
    s32 sound;
    u8 pad490[0x840 - 0x490];
    s32 mode;
    u8 pad844[0x8B8 - 0x844];
    s32 blend;
};
struct Vehicle {
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual void unused7();
    virtual void unused8();
    virtual void unused9();
    virtual void unusedA();
    virtual void enter();
    u8 pad4[0x54];
    s32 state;
};
struct Action;
typedef s32 (Action::*State)();
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    State next;
    Vehicle *vehicle;
    u8 pad38[8];
    Name idle, drive, turn, forward;
};

}

extern "C" {
extern void *D_006A331C;
extern const State D_00713488;
extern const char D_00713490[];
extern const char D_007134A8[];
extern const char D_007134C0[];
extern const char D_007134D8[];
extern const char D_007134F0[];
extern const char D_00713508[];
extern const char D_00713520[];
extern const char D_00713538[];
extern const char D_00713550[];
extern const char D_00713568[];
extern const char D_00713580[];
extern const char D_00713598[];
extern const char D_007135B0[];
extern const char D_007135C8[];
void func_002B8354(void *, f32, f32);
Vehicle *func_003A5C28();
void func_00344798(Actor *);
Handle *func_00344D90(Actor *);
void *func_00344DA0(Actor *);
void *func_0031B15C(void *);
void func_0033CBF0(Actor *, s32);
void func_00344760(Actor *);
void func_0031AD78(Playback *, f32);
void func_0031AE0C(Playback *, f32, f32, f32);
void func_0031AE68(Clip *, const Name *, const Playback *);
void func_0031AF8C(void *, Clip *, s32, f32);
s32 func_00350970();
s32 func_00350988();
s32 func_00351218(Action *);
/* matching device: the definition returns the name by value; an explicit result pointer keeps it first in the frame. */
void Octaword_fromText(Name *, const char *);
}

static inline void start(void *target, Clip &clip, s32 blend, f32 speed)
{
    func_0031AF8C(target, &clip, blend, speed);
}

extern "C" s32 func_005B1BB0(Action *self)
{
    Actor *actor = self->actor;
    /* The clip and name of each case keep their own slots in the frame. */
    Name loaded;
    Clip clip3;
    Name name3;
    Playback playback, playback3;
    Clip clip0;
    Name name0;
    Clip clip1;
    Name name1;
    /* matching device: read the camera before the sound store. */
    void *camera = D_006A331C;
    actor->sound = 0x735F;
    func_002B8354(camera, 0.5f, 0.08f);
    self->vehicle = func_003A5C28();
    self->vehicle->enter();
    func_00344798(actor);
    actor->mode = 41;
    actor->blend = 0;
    func_0031B15C(func_00344D90(actor)->node);
    func_0033CBF0(actor, 0);
    func_00344760(actor);
    switch (self->vehicle->state) {
    case 0: {
        Octaword_fromText(&loaded, !func_00350970() ? D_007134A8 : D_00713490);
        name0 = loaded;
        func_0031AD78(&playback, 0.0f);
        func_0031AE68(&clip0, &name0, &playback);
        start(func_00344DA0(actor), clip0, 5, 1.0f);
        break;
    }
    case 3: {
        Octaword_fromText(&loaded, !func_00350970() ? D_007134D8 : D_007134C0);
        name3 = loaded;
        func_0031AD78(&playback3, 0.0f);
        func_0031AE68(&clip3, &name3, &playback3);
        start(func_00344DA0(actor), clip3, 5, 1.0f);
        break;
    }
    case 2:
        if (!func_00350970()) {
            Octaword_fromText(&loaded, D_00713508);
            self->idle = loaded;
            Octaword_fromText(&loaded, D_00713520);
            self->drive = loaded;
            Octaword_fromText(&loaded, D_00713538);
            self->forward = loaded;
            Octaword_fromText(&loaded, D_00713550);
            self->turn = loaded;
        } else {
            Octaword_fromText(&loaded, D_007134F0);
            self->idle = loaded;
            Octaword_fromText(&loaded, D_00713568);
            self->drive = loaded;
            Octaword_fromText(&loaded, D_00713580);
            self->forward = loaded;
            Octaword_fromText(&loaded, D_00713598);
            self->turn = loaded;
        }
#ifndef VERSION_SCPS_15096
        if (!func_00350988() && !func_00350970()) {
            Effect *effect = self->actor->part->skeleton->effect;
            if (effect)
                effect->mode = 0;
        }
#endif
        break;
    case 1: {
        Octaword_fromText(&loaded, !func_00350970() ? D_007135C8 : D_007135B0);
        name1 = loaded;
        func_0031AE0C(&playback, 0.0f, 26.0f, 26.0f);
        func_0031AE68(&clip1, &name1, &playback);
        start(func_00344DA0(actor), clip1, 5, 1.0f);
#ifndef VERSION_SCPS_15096
        if (func_00350988() == 3) {
            Effect *effect = self->actor->part->skeleton->effect;
            if (effect)
                effect->visible = 0;
        }
#endif
        break;
    }
    }
    self->next = D_00713488;
    return func_00351218(self);
}
