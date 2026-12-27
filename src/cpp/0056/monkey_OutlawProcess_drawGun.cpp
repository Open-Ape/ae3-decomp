#include "common.h"

struct State { int first, second; };
struct Name {
    s128 v[2];
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(*this)); }
};
struct Obj { virtual ~Obj(); };
struct Body { u8 pad[0x100]; f32 t; };
struct Actor { u8 pad[0x14]; Body *body; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
    u8 pad14[0x70];
    bool done;
};
extern "C" const State monkey_OutlawProcess_Step_ActNormally;
extern const Name D_007073F0;
extern const Name D_00707410;
extern "C" Obj *monkeyProcess_createMotion(void *, Name, f32, f32);
extern "C" s32 Puppet_attachModel(Body *, Name);
extern "C" int monkeyTask_update(Obj **, int, int, int);
extern "C" int monkeyProcess_update(void *, int);

/* The outlaw pulls out a new revolver, which appears in its hand a third of the way through the motion. */
extern "C" int monkey_OutlawProcess_drawGun(Action *p, int arg)
{
    Actor *actor = p->actor;
    Body *body = actor->body;
    if (!p->task) {
        Obj *n = monkeyProcess_createMotion(actor, D_007073F0, 1.0f, 0.0f);
        delete p->task;
        p->task = n;
        p->done = false;
    } else if (!p->done && body->t > 0.33f) {
        Puppet_attachModel(actor->body, D_00707410);
        p->done = true;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        next = monkey_OutlawProcess_Step_ActNormally;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
