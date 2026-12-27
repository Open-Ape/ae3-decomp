#include "common.h"

typedef struct { int first, second; } State;
typedef struct Obj Obj;
typedef struct { u8 pad[0x20]; int h; } Actor;
typedef struct {
    void *vt;
    Actor *actor;
    int a8;
    int aC;
    State state;
    Obj *task;
    int pad1C;
    u8 flag;
    u8 pad21[0x5F];
    f32 timer;
} Action;
const State D_00704EB8;
Obj *monkeyProcess_createNormal(void *, int, int, int, int);
int senses_getAlarm(int);
int monkeyTask_update(Obj **, int, int, int);
int monkeyProcess_update(void *, int);

/* Usual step of the city monkey: behaves like a normal one until a stage object such as a car hits it, then changes to
 * the dizzy step. */
int monkey_CityProcess_actNormally(Action *p, int arg)
{
    Actor *actor = p->actor;
    if (p->flag) {
        if (!p->task || monkeyTask_update(&p->task, arg, 0, 1)) {
            State copy, next;
            next = D_00704EB8;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
            p->timer = -1.0f;
            return monkeyProcess_update(p, arg);
        }
    } else if (!p->task) {
        Obj *n;
        if (senses_getAlarm(actor->h) == 1)
            n = monkeyProcess_createNormal(actor, 0, p->a8, p->aC, 2);
        else
            n = monkeyProcess_createNormal(actor, 0, p->a8, p->aC, 0);
        {
            void *old = p->task;
            if (old)
                (*(void (***)(void *))old)[1](old);
        }
        p->task = n;
    }
    monkeyTask_update(&p->task, arg, 0, 0);
    return 0;
}
