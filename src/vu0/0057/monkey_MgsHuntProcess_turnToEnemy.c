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
int senses_seesEnemy(void *);
v4sf senses_getTarget(void *);
void *monkeyProcess_createTurn(Actor *, v4sf, int);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* Turns the guard at the end of its way to the player, if it sees him, and then lets it taunt or look around. */
int monkey_MgsHuntProcess_turnToEnemy(Action10 *p, int arg)
{
    Actor *actor = p->actor;
    void *target = actor->target;
    if (!p->task) {
        v4sf v;
        void *task;
        void *old;
        if (!senses_seesEnemy(target))
            goto skip;
        v = senses_getTarget(target);
        v = __builtin_mips5900_vsub(15, v, actor->base[4], v);
        task = monkeyProcess_createTurn(actor, v, 1);
        old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State next, copy;
        next = D_00707E00;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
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
        return monkeyProcess_update(p, arg);
    }
}
