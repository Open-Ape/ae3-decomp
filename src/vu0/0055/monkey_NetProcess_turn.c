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

extern const State D_00704B80;
void *monkeyProcess_createTurn(void *,s128,int);
s128 senses_getTarget(void **);
s32 monkeyTask_update(void *, s32, u8, u8);
s32 monkeyProcess_update(void **, int);

/* First step of a net attack: turns the monkey to its target and then marks it as attacking. */
int monkey_NetProcess_turn(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void **target = *(void ***)(actor + 0x20);
        Vec end = (Vec)senses_getTarget(target);
        char *model = *(char **)(actor + 0x14);
        Vec start = *(Vec *)(model + 0x40);
        Vec delta = __builtin_mips5900_vsub(15, end, start, end);
        void *task = monkeyProcess_createTurn(actor, (s128)delta, 1);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_00704B80;
        *(_Bool *)(actor + 0x52) = 1;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update((void **)p, arg);
    }
    return 0;
}
