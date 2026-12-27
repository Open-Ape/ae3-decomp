#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    char pad[24];
    State state;
    void *task;
} Action28;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;

extern const State D_00704E00;
extern const State D_00704E08;
extern const State D_00705468;
void *monkeyProcess_createDance(void *);
void *monkeyProcess_createCharmed(void *);
void *monkeyProcess_createNotice(void *);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* Step of a monkey that sees a dance: lets it dance along until that ends or it is hurt, and then be calm. */
int monkey_NormalProcess_dance(Action28 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = monkeyProcess_createDance(actor);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, *((unsigned char *)p + 0x32))) {
        State copy, next;
        next = D_00704E00;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}

/* Step of a monkey that has fallen for the player: runs the charmed process, and goes on as if it was hurt. */
int monkey_NormalProcess_beCharmed(Action28 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = monkeyProcess_createCharmed(actor);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, *((unsigned char *)p + 0x32))) {
        State copy, next;
        next = D_00704E08;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}

/* Startles the waiting monkey when it is alarmed, then goes on with the alarmed step. */
int monkey_DanceWaitProcess_noticeEnemy(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = monkeyProcess_createNotice(actor);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, *((unsigned char *)p + 0x38))) {
        State copy, next;
        next = D_00705468;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
