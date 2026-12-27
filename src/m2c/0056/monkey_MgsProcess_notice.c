#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    char pad[0x28];
    State state;
    void *task;
    int pad3C;
    u8 flag;
} Action;

extern const State monkey_MgsProcess_Step_Hurt;
extern const State D_00707D30;
void *monkeyProcess_createNotice(void *);
int monkeyTask_update(void **, int, int, int);
void mgsStage_raiseAlert(int);
int monkeyProcess_update(void *, int);

/* Startles the guard that has noticed the player; the alarm of the stage hears of it, and then the guard calls for help. */
int monkey_MgsProcess_notice(Action *p, int arg)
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
        State next, copy;
        if (p->flag) {
            next = monkey_MgsProcess_Step_Hurt;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else {
            copy = D_00707D30;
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
