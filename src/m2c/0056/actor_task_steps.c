#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;
typedef struct {
    void *vt;
    char *actor;
    char pad[40];
    State state;
    void *task;
} Action38;

extern const State D_007056B8;
extern const State D_00707AD8;
extern const State D_00707CE8;
void *func_0030D0DC(void *);
void *func_003152C4(void *, int);
void *func_00310F98(void *, int);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_00561DC0(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = func_0030D0DC(actor);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_007056B8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}

int func_0056EE9C(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = func_003152C4(actor, 1);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_00707AD8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}

int func_0056F9A4(Action38 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = func_00310F98(actor, 1);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_00707CE8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}
