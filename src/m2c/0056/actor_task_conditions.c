#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;

extern const State D_007055A8;
void *monkeyProcess_createLookAround(void *, int);
int senses_getAlarm(void *);
extern const State D_00705708;
s128 droppedGadget_getLandingPlace(void);
void *monkeyProcess_createGoTo(void *, s128, int, int);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* Second step: the monkey looks around once without a question mark; ends the calming down if it is alarmed again. */
int monkey_CalmDownProcess_lookAround(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = monkeyProcess_createLookAround(actor, 1);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        if (senses_getAlarm(*(void **)(actor + 0x20)) == 1) return 1;
        next = D_007055A8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}

/* Lets the monkey run to the dropped gadget; if it arrives, the next step picks the gadget up. */
int monkey_PickUpGadgetProcess_goToGadget(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = monkeyProcess_createGoTo(actor, droppedGadget_getLandingPlace(), 0, 1);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        if (*(int *)((char *)p + 0x14) == 2) {
            State copy, next;
            next = D_00705708;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        }
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
