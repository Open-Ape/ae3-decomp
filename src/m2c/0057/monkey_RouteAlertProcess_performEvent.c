#include "common.h"

void *monkeyProcess_createEvent(void *, void *);
int monkeyTask_update(void *, int, int, int);
void monkeyEvent_restart(void *, int);

typedef struct {
    u8 pad0[4];
    char *actor;
    u8 pad8[8];
    void *task;
    u8 pad14[0xC];
    void *target;
} Action;

/* Last step of !alert: carries out the action that became possible, for example an attack, and starts its waiting time
 * again. */
int monkey_RouteAlertProcess_performEvent(Action *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = monkeyProcess_createEvent(actor, p->target);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        monkeyEvent_restart(p->target, 0);
        return 2;
    }
    return 0;
}
