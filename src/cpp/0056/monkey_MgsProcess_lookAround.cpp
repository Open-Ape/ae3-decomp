#include "common.h"

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x20]; int h; };
struct Action {
    void *vt;
    Actor *actor;
    u8 sub[0x28];
    State state;
    Obj *task;
    u8 pad3C[4];
    bool flag;
};
extern "C" const State monkey_MgsProcess_Step_Hurt;
extern "C" const State D_00707D18;
extern "C" const State monkey_MgsProcess_Step_Patrol;
extern "C" Obj *monkeyProcess_createLookAround(Actor *, bool);
extern "C" void MGSDispUI_showEnemySpeak(int);
extern "C" int senses_getAlarm(int);
extern "C" int monkeyTask_update(Obj **, int, int, int);
extern "C" int monkeyProcess_update(void *, int);

#define SET_NEXT(D) \
    next = D; p->state.first = next.first; copy.first = next.first; \
    p->state.second = next.second; copy.second = next.second
#define SET_COPY(D) \
    copy = D; p->state.first = copy.first; next.first = copy.first; \
    p->state.second = copy.second; next.second = copy.second

/* Lets a suspicious guard look around and speak; goes back to patrol with another remark if it finds nobody. */
extern "C" int monkey_MgsProcess_lookAround(Action *p, int arg)
{
    Actor *actor = p->actor;
    int h = actor->h;
    int r;
    if (!p->task) {
        Obj *n = monkeyProcess_createLookAround(actor, false);
        delete p->task;
        p->task = n;
        MGSDispUI_showEnemySpeak(0);
    }
    bool b = senses_getAlarm(h) == 1;
    if (monkeyTask_update(&p->task, arg, 0, p->flag || b)) {
        State next, copy;
        if (p->flag) {
            SET_NEXT(monkey_MgsProcess_Step_Hurt);
        } else if (b) {
            SET_COPY(D_00707D18);
        } else {
            SET_NEXT(monkey_MgsProcess_Step_Patrol);
            MGSDispUI_showEnemySpeak(1);
        }
        r = monkeyProcess_update(p, arg);
    } else {
        r = 0;
    }
    return r;
}
