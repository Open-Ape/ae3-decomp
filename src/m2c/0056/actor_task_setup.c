#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;

extern const State D_007055A0;
extern const State monkey_CalmProcess_Step_Idle;
void *monkeyProcess_createBrake(void *);
void *monkeyProcess_createTurn(void *, s128, int);
s128 randomHorizontalDirection(void);
void monkeyBody_setMood(void *, int);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* First step: a monkey that is still running fast slides to a stop before it looks around. */
int monkey_CalmDownProcess_brake(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        monkeyBody_setMood(actor, 1);
        void *task = monkeyProcess_createBrake(actor);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_007055A0;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}

/* Turns a monkey without a path in a random direction after it has cheered, then lets it idle. */
int monkey_CalmProcess_turn(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = monkeyProcess_createTurn(actor, randomHorizontalDirection(), 0);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        next = monkey_CalmProcess_Step_Idle;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
