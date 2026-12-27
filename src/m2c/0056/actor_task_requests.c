#include "common.h"

typedef struct { int first, second; } State;
typedef struct { void *vt; char *actor; State state; void *task; int pad; char *target; int pending; char gap[16]; unsigned char flag; } Action10;
extern const State D_00706F28, monkey_FlyingProcess_Step_ShootOrFlee;
void *monkeyProcess_createNotice(void *);
void *monkeyProcess_createMotion(void *, void *, float, float);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* The flying monkey is startled because it has noticed its enemy; afterwards it shoots or flees. */
int monkey_FlyingProcess_noticeEnemy(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = monkeyProcess_createNotice(actor);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, p->flag)) {
        State copy, next;
        char scratch[160]; /* Unused space retained in the retail stack frame. */
        next = monkey_FlyingProcess_Step_ShootOrFlee;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    p->pending = 0;
    return 0;
}
