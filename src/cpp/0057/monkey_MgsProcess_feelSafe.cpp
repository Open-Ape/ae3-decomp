#include "common.h"

struct State { int first, second; };
struct Name {
    s128 v[2];
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x20]; int h; };
struct Action {
    void *vt;
    Actor *actor;
    u8 pad8[0x28];
    State state;
    Obj *task;
    int pad3C;
    bool flag;
};
extern "C" const State monkey_MgsProcess_Step_Patrol;
extern "C" const State monkey_MgsProcess_Step_Hurt;
extern const Name D_00707D50;
extern "C" void senses_reset(int, int);
extern "C" void monkeyBody_setMood(void *, int);
extern "C" Obj *monkeyProcess_createMotion(void *, Name, f32, f32);
extern "C" int monkeyTask_update(Obj **, int, int, int);
extern "C" int monkeyProcess_update(void *, int);

/* Calms the guard down after a hunt: it forgets the player, shows that it feels safe and goes back on patrol. */
extern "C" int monkey_MgsProcess_feelSafe(Action *p, int arg)
{
    Actor *actor = p->actor;
    int r;
    if (!p->task) {
        senses_reset(actor->h, 0);
        monkeyBody_setMood(actor, 0);
        Obj *n = monkeyProcess_createMotion(actor, D_00707D50, 1.0f, 0.0f);
        delete p->task;
        p->task = n;
    }
    if (monkeyTask_update(&p->task, arg, 0, p->flag)) {
        State next, copy;
        if (p->flag) {
            next = monkey_MgsProcess_Step_Hurt;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else {
            copy = monkey_MgsProcess_Step_Patrol;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        }
        r = monkeyProcess_update(p, arg);
    } else {
        r = 0;
    }
    return r;
}
