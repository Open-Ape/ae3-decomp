#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    int f10;
    f32 f14;
    void *ref;
    f32 f1C;
    int f20;
} Task;
typedef struct { void *vt; char *actor; u8 sub[0x28]; State state; void *task; int pad; u8 flag; } Action;
extern const State monkey_MgsHuntProcess_Step_WalkToSpot;
extern const State monkey_MgsProcess_Step_Hurt;
extern const State D_00707D40;
extern u8 monkey_MgsHuntProcess_vtable[];
void *_Znwj(unsigned);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);
int senses_seesEnemy(void *);
void *senses_getEnemy(void *);
int isPlayer(void *);
void mgsStage_raiseAlert(int);

/* Lets the guard hunt the player until the alarm of the stage is over; keeps the alarm alive as long as it sees him. */
int monkey_MgsProcess_hunt(Action *p, int arg)
{
    char *actor = p->actor;
    void *target = *(void **)(actor + 0x20);
    State init;
    State next, copy;
    if (!p->task) {
        Task *task = _Znwj(0x24);
        void *old;
        task->f10 = 0;
        init = monkey_MgsHuntProcess_Step_WalkToSpot;
        task->actor = actor;
        task->state.first = init.first;
        task->ref = p->sub;
        task->f14 = 0;
        task->vt = monkey_MgsHuntProcess_vtable;
        task->f1C = 0;
        task->state.second = init.second;
        old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, p->flag)) {
        if (p->flag) {
            next = monkey_MgsProcess_Step_Hurt;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else {
            copy = D_00707D40;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        }
        return monkeyProcess_update(p, arg);
    }
    if (senses_seesEnemy(target)) {
        if (isPlayer(senses_getEnemy(target)))
            mgsStage_raiseAlert(1);
    }
    return 0;
}
