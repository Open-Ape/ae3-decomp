#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;

extern const State D_007085C8;
void *_Znwj(unsigned);
void func_0057880C(void *, void *, void *, int);
void func_0057894C(void *, void *, void *);
void func_005789C4(void *, void *, void *);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_00577694(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = _Znwj(0x1C);
        void *old;
        func_0057880C(task, actor, *(void **)((char *)p + 0x20), 0);
        old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_007085C8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}

int func_005779FC(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = _Znwj(0x18);
        void *old;
        func_0057894C(task, actor, *(void **)((char *)p + 0x20));
        old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_007085C8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}

int func_00577AD8(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = _Znwj(0x90);
        void *old;
        func_005789C4(task, actor, *(void **)((char *)p + 0x20));
        old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_007085C8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}
