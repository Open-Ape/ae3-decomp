#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;

extern const State D_00707D38;
extern const State D_007081D8;
void *func_0030E188(void *, void *);
void func_00311318(void *, int);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_00570EEC(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = func_0030E188(actor, *(void **)((char *)p + 0x20));
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        func_00311318(*(void **)((char *)p + 0x20), 0);
        next = D_00707D38;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}

int func_00574F8C(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = func_0030E188(actor, *(void **)((char *)p + 0x1C));
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        func_00311318(*(void **)((char *)p + 0x1C), 0);
        next = D_007081D8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}
