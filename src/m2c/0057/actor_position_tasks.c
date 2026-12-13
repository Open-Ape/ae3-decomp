#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;

extern const State D_00708210;
extern const State D_007081D0;
extern const State D_00708F40;
void *func_0030C15C(void *, void *, float, float);
extern const float D_00708218[], D_0070821C[], D_0070822C[], D_00708F50[];

static inline float scalar(const float *p)
{
    register const float *ptr asm("t7") = p;
    __asm__("" : "+r"(ptr));
    return *ptr;
}

int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_00575A34(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        float first = scalar(D_00708218);
        void *task = func_0030C15C(actor, *(char **)(actor + 0x10) + 0x260, first, scalar(D_0070821C));
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_00708210;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}

int func_00575C04(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        float first = scalar(D_0070822C);
        void *task = func_0030C15C(actor, *(char **)(actor + 0x10) + 0x240, first, 0.0f);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_007081D0;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}

int func_0057EB5C(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        float first = scalar(D_00708F50);
        void *task = func_0030C15C(actor, *(char **)((char *)p + 0x18) + 0x20, first, 0.0f);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_00708F40;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}
