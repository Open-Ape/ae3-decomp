#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;

extern const State D_007088C8;
void *monkeyProcess_createMadden(void *, int);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* First step of a monkey that is not mad yet: it flies into a rage, then starts to shovel. */
int monkey_MadShovelProcess_goMad(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = monkeyProcess_createMadden(actor, 1);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_007088C8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
