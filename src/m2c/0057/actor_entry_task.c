#include "common.h"

typedef struct { int first, second; } State;
/* Provisional field names. Each selectable entry occupies 32 bytes. */
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
    char gap[12];
    char names[3][32];
    int count;
} Action10;
extern const State D_00708220;
extern const float D_00708228[];
extern char D_00698E48[];
int func_0036F508(void *, int, int);
void *func_0030C15C(void *, void *, float, float);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_00575B14(Action10 *p, int arg)
{
    register char *actor asm("s1") = p->actor;
    if (!p->task) {
        register int index asm("v0") = func_0036F508(D_00698E48, 0, p->count);
        const float *scale = D_00708228;
        /* Keep the selected index live until the scale address is ready. */
        __asm__("" : "+r"(scale), "+r"(index), "+r"(actor));
        void *task = func_0030C15C(actor, p->names[index], *scale, 0);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_00708220;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}
