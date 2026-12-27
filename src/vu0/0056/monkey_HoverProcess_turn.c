#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;


typedef float Vec __attribute__((vector_size(16)));

extern const State D_007065A8;
void *monkeyProcess_createTurn(void *,s128,int);
s32 monkeyTask_update(void *, s32, u8, u8);
s32 monkeyProcess_update(void **, int);

/* Second step of the attack in flight: the monkey turns towards the first point of its path before it takes off. */
int monkey_HoverProcess_turn(Action10 *p, int arg)
{
    if (!p->task) {
        Vec end = *(Vec *)((char *)p + 0x80);
        Vec start = *(Vec *)((char *)p + 0x70);
        Vec delta = __builtin_mips5900_vsub(15, end, start, end);
        void *task = monkeyProcess_createTurn(p->actor, (s128)delta, 1);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_007065A8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update((void **)p, arg);
    }
    return 0;
}
