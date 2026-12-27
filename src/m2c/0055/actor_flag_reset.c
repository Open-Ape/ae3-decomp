#include "common.h"

/* Keep the EE stack copies and flag reset in their observed store order. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    volatile State state;
    void *task;
} Action10;

extern const State D_00705468;
void *monkeyProcess_createFlinch(void *, s128);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* Lets the waiting monkey flinch from a hit, then goes on with the alarmed step. */
int monkey_DanceWaitProcess_flinch(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = monkeyProcess_createFlinch(actor, *(s128 *)((char *)p + 0x40));
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        volatile State copy, next;
        next.first = D_00705468.first;
        next.second = D_00705468.second;
        copy.first = D_00705468.first;
        copy.second = D_00705468.second;
        *((volatile unsigned char *)p + 0x38) = 0;
        p->state.first = D_00705468.first;
        p->state.second = D_00705468.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
