#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;

extern const State D_00708A48;
int func_003176AC(void *);
void *func_0030C1D4(void *);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_0057C27C(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        if (!func_003176AC(actor))
            goto skip;
        void *task = func_0030C1D4(actor);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State next, copy;
        next = D_00708A48;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    /* Keep the two transition paths separate in the EE optimizer. */
    __asm__ volatile("" ::: "memory");
    return 0;
skip:
    {
        State next, copy;
        next = D_00708A48;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
}
