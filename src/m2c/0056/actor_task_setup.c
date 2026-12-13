#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;

extern const State D_007055A0;
extern const State D_007055E0;
void *func_0030C1D4(void *);
void *func_0030C21C(void *, s128, int);
s128 func_00359D80(void);
void func_003103A8(void *, int);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_00561258(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        func_003103A8(actor, 1);
        void *task = func_0030C1D4(actor);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_007055A0;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}

int func_00561C58(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = func_0030C21C(actor, func_00359D80(), 0);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_007055E0;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}
