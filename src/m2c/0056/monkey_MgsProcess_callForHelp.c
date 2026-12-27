#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    char pad[0x28];
    State state;
    void *task;
    int pad2;
    u8 flag;
} Action;
typedef struct { void *vt; char *actor; int a8; char pad[0x24]; int a30; } Task;

extern const State D_00707CD0;
extern const State monkey_MgsProcess_Step_Hurt;
extern char monkey_MgsCallForHelpProcess_vtable[];
void *_Znwj(unsigned);
void mgsStage_raiseAlert(int);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* Lets the guard call the others by phone, and then hunt the player; a hit stops the call. */
int monkey_MgsProcess_callForHelp(Action *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        Task *task = _Znwj(sizeof(Task));
        task->actor = actor;
        task->a8 = 0;
        task->vt = monkey_MgsCallForHelpProcess_vtable;
        task->a30 = 0;
        {
            void *old = p->task;
            if (old)
                (*(void (***)(void *))old)[1](old);
        }
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, p->flag)) {
        State next, copy;
        if (p->flag) {
            next = monkey_MgsProcess_Step_Hurt;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else {
            copy = D_00707CD0;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        }
        return monkeyProcess_update(p, arg);
    }
    mgsStage_raiseAlert(1);
    return 0;
}
