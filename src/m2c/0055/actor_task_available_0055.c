#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;

extern const State D_00704A00;
int monkeyBody_runsFast(void *);
void *monkeyProcess_createBrake(void *);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* First step of a turn: lets a monkey that runs fast brake before it turns; goes on with the turn at once if it does
 * not. */
int monkey_TurnProcess_brake(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        if (!monkeyBody_runsFast(actor))
            goto skip;
        void *task = monkeyProcess_createBrake(actor);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State next, copy;
        next = D_00704A00;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    /* Keep the two transition paths separate in the EE optimizer. */
    __asm__ volatile("" ::: "memory");
    return 0;
skip:
    {
        State next, copy;
        next = D_00704A00;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
}
