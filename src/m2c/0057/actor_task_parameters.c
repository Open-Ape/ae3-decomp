#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;

extern const State D_007081C8;
extern const State D_00708060;
void *func_00316084(void *, void *);
void *func_0030C360(void *, s128, int, int);
extern const State D_007085C8;
void func_0030FFD0(void *, int);
typedef struct { s128 lo, hi; } Name;
extern const Name D_00708040;
int func_003179C0(Name);
void *func_00312854(void *, int);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_00574630(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = func_00316084(actor, (char *)p + 0x30);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        func_0030FFD0(actor, 0);
        next = D_007081C8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}

int func_00572610(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        Name name = D_00708040;
        void *task = func_00312854(actor, func_003179C0(name));
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_00708060;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}

int func_00577774(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = func_0030C360(actor, *(s128 *)(*(char **)((char *)p + 0x20) + 0x20), 0,
                                  *((unsigned char *)p + 0x18));
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        func_0030FFD0(actor, 0);
        next = D_007085C8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}
