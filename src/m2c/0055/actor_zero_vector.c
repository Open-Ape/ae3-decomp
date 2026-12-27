#include "m2c_ee_packed.h"
void monkeyBody_setMood(void *, int);

/* Keep the EE stack copies and flag reset in their observed store order. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    char pad[8];
    volatile State state;
    void *task;
} Action18;

extern const State D_00704E40;
void *monkeyProcess_createKnockDown(void *, s128);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* Step after the dizziness: knocks the city monkey down, then lets it behave normally again and accept a new hit. */
int monkey_CityProcess_knockDown(Action18 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        monkeyBody_setMood(actor, 2);
        void *task = monkeyProcess_createKnockDown(actor, m2c_ee_vec4_bits(0, 0, 0, 0));
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        volatile State copy, next;
        next.first = D_00704E40.first;
        next.second = D_00704E40.second;
        copy.first = D_00704E40.first;
        copy.second = D_00704E40.second;
        *((volatile unsigned char *)p + 0x20) = 0;
        p->state.first = D_00704E40.first;
        p->state.second = D_00704E40.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
