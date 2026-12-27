#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;

extern const State D_007081C8;
extern const State monkey_CounterProcess_Step_Strike;
void *monkeyProcess_createSequence(void *, void *);
void *monkeyProcess_createHop(void *, s128, int, int);
extern const State monkey_RouteProcess_Step_ChooseNextPoint;
void monkeyBody_findTriangle(void *, int);
typedef struct { s128 lo, hi; } Name;
extern const Name D_00708040;
int monkeyGuard_find(Name);
void *monkeyProcess_createSpinGuard(void *, int);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* Step of a route for the action !jump: the monkey turns and jumps to the point, then goes on to the next one. */
int monkey_RouteProcess_jumpToPoint(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = monkeyProcess_createHop(actor, *(s128 *)(*(char **)((char *)p + 0x20) + 0x20), 0,
                                  *((unsigned char *)p + 0x18));
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        monkeyBody_findTriangle(actor, 0);
        next = monkey_RouteProcess_Step_ChooseNextPoint;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
