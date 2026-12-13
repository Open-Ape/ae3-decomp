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
void *func_00310E0C(void *, s128);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_0055FEA4(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = func_00310E0C(actor, *(s128 *)((char *)p + 0x40));
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        volatile State copy, next;
        next.first = D_00705468.first;
        next.second = D_00705468.second;
        copy.first = D_00705468.first;
        copy.second = D_00705468.second;
        *((volatile unsigned char *)p + 0x38) = 0;
        p->state.first = D_00705468.first;
        p->state.second = D_00705468.second;
        return func_00316174(p, arg);
    }
    return 0;
}
