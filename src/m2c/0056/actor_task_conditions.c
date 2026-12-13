#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;

extern const State D_007055A8;
void *func_0030D124(void *, int);
int func_003167B0(void *);
extern const State D_00705708;
s128 func_003170BC(void);
void *func_0031622C(void *, s128, int, int);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_00561328(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = func_0030D124(actor, 1);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        if (func_003167B0(*(void **)(actor + 0x20)) == 1) return 1;
        next = D_007055A8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}

int func_005622D0(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = func_0031622C(actor, func_003170BC(), 0, 1);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        if (*(int *)((char *)p + 0x14) == 2) {
            State copy, next;
            next = D_00705708;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        }
        return func_00316174(p, arg);
    }
    return 0;
}
