#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    u8 pad[0x14];
    v4sf *base;
    u8 pad18[8];
    void *target;
} Actor;
typedef struct {
    void *vt;
    Actor *actor;
    State state;
    void *task;
} Action10;

extern const State D_00707E00;
int func_003167BC(void *);
v4sf func_003167D4(void *);
void *func_0030C21C(Actor *, v4sf, int);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_00570FB8(Action10 *p, int arg)
{
    Actor *actor = p->actor;
    void *target = actor->target;
    if (!p->task) {
        v4sf v;
        void *task;
        void *old;
        if (!func_003167BC(target))
            goto skip;
        v = func_003167D4(target);
        v = __builtin_mips5900_vsub(15, v, actor->base[4], v);
        task = func_0030C21C(actor, v, 1);
        old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State next, copy;
        next = D_00707E00;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    __asm__ volatile("" ::: "memory"); /* matching device: barrier keeps the two transition paths apart */
    return 0;
skip:
    {
        State next, copy;
        next = D_00707E00;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
}
