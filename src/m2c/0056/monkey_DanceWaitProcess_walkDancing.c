#include "common.h"

typedef struct { int first, second; } State;
typedef struct { int pad[5]; int motion; int reserved[2]; void **control; } Actor;
typedef struct { void *vt; Actor *actor; State state; void *task; int pad[3]; s128 value; } Action;
typedef struct { void *vt; Actor *actor; int pad[10]; float scale; int tail[3]; } Task;
extern const State D_00705480;
extern char monkey_DanceWalkProcess_vtable[];
void *_Znwj(unsigned);
void monkeyBody_setMood(void *, int);
void senses_reset(void **, int);
void Puppet_setDirection(int, s128);
int monkeyTask_update(void *, int, u8, u8);
int monkeyProcess_update(void **, int);

/* Turns the monkey to its first direction and lets it dance forward once it sees a dance; afterwards it behaves
 * normally. */
int monkey_DanceWaitProcess_walkDancing(Action *p, int arg)
{
    Actor *actor = p->actor;
    if (!p->task) {
        monkeyBody_setMood(actor, 0);
        senses_reset(actor->control, 0);
        int motion = actor->motion;
        Puppet_setDirection(motion, p->value);
        Task *task = _Znwj(sizeof(Task));
        task->actor = actor;
        task->vt = monkey_DanceWalkProcess_vtable;
        task->scale = -1.0f;
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_00705480;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update((void **)p, arg);
    }
    return 0;
}
