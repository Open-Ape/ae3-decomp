#include "common.h"

/* Provisional field names and layouts. */
struct State { int first, second; };
struct Name {
    s128 v[2];
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};
struct Task { virtual ~Task(); };
struct Body { u8 pad[0x40]; s128 pos; };
struct Actor {
    u8 pad[0x14];
    Body *body;
};
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Task *task;
    u8 pad14[0x6C];
    int count;
};
extern "C" int monkeyTask_update(Task **, int, int, int);
extern "C" int monkeyProcess_update(Action *, int);
extern const Name D_00707360, D_00707380, D_007073A0, D_007073C0;
extern const State monkey_OutlawProcess_Step_ActNormally, monkey_OutlawProcess_Step_DrawGun;
extern "C" int Puppet_detachModel(Body *, Name);
extern "C" int sound_playAt(const Name &, s128, int, int, u8, int, u8, f32);
extern "C" void *monkeyProcess_createMotion(Actor *, Name, f32, f32);
extern "C" void monkey_OutlawProcess_allowShooting(Action *, int);

/* A hit knocks the revolver out of the hand of the outlaw; it draws a new one, but after the tenth time it stops
 * shooting. */
extern "C" int monkey_OutlawProcess_dropGun(Action *self, int arg)
{
    Actor *actor = self->actor;
    Body *body = actor->body;
    if (!self->task) {
        Puppet_detachModel(body, D_00707360);
        {
            s128 pos = body->pos;
            Name sound(D_00707380);
            sound_playAt(sound, pos, 64, 64, 0, 0, 0, 1.0f);
        }
        {
            s128 pos = body->pos;
            Name sound(D_007073A0);
            sound_playAt(sound, pos, 64, 64, 0, 0, 0, 1.0f);
        }
        Task *task = (Task *)monkeyProcess_createMotion(actor, D_007073C0, 1.0f, 0.0f);
        delete self->task;
        self->task = task;
    }
    if (monkeyTask_update(&self->task, arg, 0, 0)) {
        State next, copy;
        if (--self->count) {
            next = monkey_OutlawProcess_Step_DrawGun;
            self->state.first = next.first;
            copy.first = next.first;
            self->state.second = next.second;
            copy.second = next.second;
            return monkeyProcess_update(self, arg);
        } else {
            monkey_OutlawProcess_allowShooting(self, 0);
            copy = monkey_OutlawProcess_Step_ActNormally;
            self->state.first = copy.first;
            next.first = copy.first;
            self->state.second = copy.second;
            next.second = copy.second;
        }
        return monkeyProcess_update(self, arg);
    }
    return 0;
}
