#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    char pad[24];
    State state;
    void *task;
} Action28;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;

extern const State D_00704E00;
extern const State D_00704E08;
extern const State D_00705468;
void *func_00310D94(void *);
void *func_0030EB9C(void *);
void *func_0030D0DC(void *);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_0055BF18(Action28 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = func_00310D94(actor);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, *((unsigned char *)p + 0x32))) {
        State copy, next;
        next = D_00704E00;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}

int func_0055C104(Action28 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = func_0030EB9C(actor);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, *((unsigned char *)p + 0x32))) {
        State copy, next;
        next = D_00704E08;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}

int func_0055FDE4(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = func_0030D0DC(actor);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, *((unsigned char *)p + 0x38))) {
        State copy, next;
        next = D_00705468;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}
