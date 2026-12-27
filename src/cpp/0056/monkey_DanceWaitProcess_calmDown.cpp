#include "common.h"

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x20]; int h; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
    u8 pad14[0x24];
    bool flag;
};
extern "C" const State D_00705440;
extern "C" const State D_00705448;
extern "C" const State D_00705458;
extern "C" Obj *monkeyProcess_createCalmDown(void *);
extern "C" int senses_seesDance(int);
extern "C" int senses_getAlarm(int);
extern "C" int monkeyTask_update(Obj **, int, int, int);
extern "C" int monkeyProcess_update(void *, int);

/* Calms the monkey down after an alarm and returns to waiting, unless it sees a dance or its enemy first. */
extern "C" int monkey_DanceWaitProcess_calmDown(Action *p, int arg)
{
    Actor *actor = p->actor;
    int h = actor->h;
    int r;
    if (!p->task) {
        Obj *n = monkeyProcess_createCalmDown(actor);
        delete p->task;
        p->task = n;
    }
    int a = senses_seesDance(h);
    bool b = senses_getAlarm(h) == 1;
    if (monkeyTask_update(&p->task, arg, 0, a || b || p->flag)) {
        State next, copy;
        if (a) {
            next = D_00705448;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else if (b) {
            copy = D_00705458;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        } else {
            copy = D_00705440;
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
