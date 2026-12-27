#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;
typedef struct {
    void *vt;
    char *actor;
    char pad[40];
    State state;
    void *task;
} Action38;

extern const State D_007056B8;
extern const State D_00707AD8;
extern const State monkey_MgsProcess_Step_Patrol;
void *monkeyProcess_createNotice(void *);
void *monkeyProcess_createMadden(void *, int);
void *monkeyProcess_createFall(void *, int);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* Startles the monkey, which has just seen its enemy, before it flees. */
int monkey_AlarmedProcess_noticeEnemy(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = monkeyProcess_createNotice(actor);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_007056B8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}

/* First step of a monkey that has lost its patience: it flies into a rage, by which its madness begins, and then
 * searches the player. */
int monkey_MadProcess_goMad(Action10 *p, int arg)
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
        next = D_00707AD8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}

/* First step of a guard that was blown into the air: lets it fall to the ground and then go on patrol. */
int monkey_MgsProcess_fall(Action38 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = monkeyProcess_createFall(actor, 1);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        next = monkey_MgsProcess_Step_Patrol;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
