#include "common.h"

typedef struct { int first, second; } State;
typedef struct { void *vt; char *actor; State state; void *task; int pad; char *target; int pending; char gap[16]; unsigned char flag; } Action10;
extern const State D_00706F28, D_00707040;
void *func_0030D0DC(void *);
void *func_0030C15C(void *, void *, float, float);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_00568CB4(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        register int active asm("t6") = 1;
        char *target = p->target;
        float scale = *(float *)(target + 0xE0);
        actor[0x52] = active;
        void *task = func_0030C15C(actor, target + 0x20, scale, 0);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_00706F28;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}

int func_00569BAC(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = func_0030D0DC(actor);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, p->flag)) {
        State copy, next;
        char scratch[160]; /* Unused space retained in the retail stack frame. */
        next = D_00707040;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    p->pending = 0;
    return 0;
}
