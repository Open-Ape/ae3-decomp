#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    int f8;
    int fC;
    u8 pad10[0x28];
    int f38;
} Task;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
    u8 pad14[0x18];
    int f2C;
    u8 pad30[0x24];
    int h;
    u8 ready;
    u8 flag;
} Action;
extern const State monkey_HangingProcess_Step_Hurt;
extern const State monkey_HangingProcess_Step_Alarmed;
extern u8 monkey_HangingShootProcess_vtable[];
void *_Znwj(unsigned);
char *monkeyEvent_getConfig(char *);
int monkeyWeapon_find(int);
void *monkeyBody_getEvent(char *);
void monkeyEvent_restart(int, int);
void monkey_HangingProcess_followHanger(Action *);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* Lets the monkey shoot while it hangs, then goes on alarmed; if it is hit meanwhile, it is hurt or the process ends. */
int monkey_HangingProcess_shoot(Action *p, int arg)
{
    char *actor = p->actor;
    State tmp, next, copy;
    if (!p->task) {
        Task *task;
        void *old;
        int v;
        p->h = (int)monkeyBody_getEvent(actor);
        task = _Znwj(0x3C);
        v = monkeyWeapon_find((int)monkeyEvent_getConfig((char *)p->h));
        task->actor = actor;
        task->f8 = v;
        task->vt = monkey_HangingShootProcess_vtable;
        task->fC = 0;
        task->f38 = 0;
        old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, p->flag)) {
        monkeyEvent_restart(p->h, 0);
        if (p->flag) {
            if (p->ready) {
                p->f2C = 0;
                tmp = monkey_HangingProcess_Step_Hurt;
                next = tmp;
                p->state.first = next.first;
                copy.first = next.first;
                p->state.second = next.second;
                copy.second = next.second;
                return monkeyProcess_update(p, arg);
            }
            return 2;
        } else {
            p->f2C = 0;
            copy = monkey_HangingProcess_Step_Alarmed;
            next = copy;
            p->state.first = next.first;
            tmp.first = next.first;
            p->state.second = next.second;
            tmp.second = next.second;
            return monkeyProcess_update(p, arg);
        }
    }
    monkey_HangingProcess_followHanger(p);
    return 0;
}
