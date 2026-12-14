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
void *func_0030C21C(void *,s128,int);
s128 func_003167D4(void **);
s32 func_003161B8(void *, s32, u8, u8);
s32 func_00316174(void **, int);

int func_00559370(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void **target = *(void ***)(actor + 0x20);
        Vec end = (Vec)func_003167D4(target);
        char *model = *(char **)(actor + 0x14);
        Vec start = *(Vec *)(model + 0x40);
        Vec delta = __builtin_mips5900_vsub(15, end, start, end);
        void *task = func_0030C21C(actor, (s128)delta, 1);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_00704B80;
        *(_Bool *)(actor + 0x52) = 1;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174((void **)p, arg);
    }
    return 0;
}
