#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;


typedef struct { s128 lo,hi; } Name;
extern const Name D_007060A0;
extern const State D_007060C0;
void *func_0030C15C(s32,void *,f32,f32);
s32 func_003161B8(void *, s32, u8, u8);
s32 func_00316174(void **, int);

int func_00563130(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        Name name = D_007060A0;
        void *task = func_0030C15C((s32)actor,&name,1.0f,0.0f);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_007060C0;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174((void **)p, arg);
    }
    return 0;
}
