#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;

extern const State monkey_MgsHuntProcess_Step_WalkToSpot;
extern const State D_007081D8;
void *monkeyProcess_createEvent(void *, void *);
void monkeyEvent_restart(void *, int);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* Carries out the event of the hunting guard, mostly a shot, and then lets it walk to the next spot. */
int monkey_MgsHuntProcess_act(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = monkeyProcess_createEvent(actor, *(void **)((char *)p + 0x20));
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        monkeyEvent_restart(*(void **)((char *)p + 0x20), 0);
        next = monkey_MgsHuntProcess_Step_WalkToSpot;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
