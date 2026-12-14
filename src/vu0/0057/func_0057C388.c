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

extern const State D_00708A38;
void *func_0030C21C(void *, s128, int);
void func_0057C7CC(Action10 *, s128);
s32 func_003161B8(void *, s32, u8, u8);
s32 func_00316174(void **, int);

int func_0057C388(Action10 *p, int arg)
{
    char *actor = p->actor;
    void **slot = &p->task;
    if (!*slot) {
        char *model = *(char **)(actor + 0x14);
        s128 point = *(s128 *)(model + 0x40);
        if (*((u8 *)p + 0x1C))
            func_0057C7CC(p,point);
        Vec end = *(Vec *)((char *)p + 0x40);
        Vec delta = __builtin_mips5900_vsub(15,end,(Vec)point,end);
        void *task = func_0030C21C(actor,(s128)delta,*((u8 *)p + 0x1D));
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(slot, arg, 0, 0)) {
        State copy, next;
        next = D_00708A38;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174((void **)p, arg);
    }
    return 0;
}
