#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;

extern const State monkey_RouteProcess_Step_ChooseNextPoint;
void *_Znwj(unsigned);
void monkey_RouteMotionProcess_construct(void *, void *, void *, int);
void monkey_RouteWaitTriggerProcess_construct(void *, void *, void *);
void monkey_RouteSnapStayProcess_construct(void *, void *, void *);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* Step of a route at a point without special action: lets the monkey play the motions listed there, then goes on to
 * the next point. */
int monkey_RouteProcess_playMotions(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = _Znwj(0x1C);
        void *old;
        monkey_RouteMotionProcess_construct(task, actor, *(void **)((char *)p + 0x20), 0);
        old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        next = monkey_RouteProcess_Step_ChooseNextPoint;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}

/* Step of a route for the action !wait_trigger: the monkey stays at the point until a trigger is switched on, then
 * goes on to the next point. */
int monkey_RouteProcess_waitForTrigger(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = _Znwj(0x18);
        void *old;
        monkey_RouteWaitTriggerProcess_construct(task, actor, *(void **)((char *)p + 0x20));
        old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        next = monkey_RouteProcess_Step_ChooseNextPoint;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}

/* Step of a route for the action !snap_stay: the monkey stays fixed to the mark of an object until a trigger has been
 * switched on and something else stops it. */
int monkey_RouteProcess_snapAndStay(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = _Znwj(0x90);
        void *old;
        monkey_RouteSnapStayProcess_construct(task, actor, *(void **)((char *)p + 0x20));
        old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        next = monkey_RouteProcess_Step_ChooseNextPoint;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
