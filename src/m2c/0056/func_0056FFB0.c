#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    int f10;
    f32 f14;
    void *ref;
    f32 f1C;
    int f20;
} Task;
typedef struct { void *vt; char *actor; u8 sub[0x28]; State state; void *task; int pad; u8 flag; } Action;
extern const State D_00707D38;
extern const State D_00707D10;
extern const State D_00707D40;
extern u8 D_006B1420[];
void *_Znwj(unsigned);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);
int func_003167BC(void *);
void *func_003167C8(void *);
int func_00221668(void *);
void func_002EB0E8(int);

int func_0056FFB0(Action *p, int arg)
{
    char *actor = p->actor;
    void *target = *(void **)(actor + 0x20);
    State init;
    State next, copy;
    if (!p->task) {
        Task *task = _Znwj(0x24);
        void *old;
        task->f10 = 0;
        init = D_00707D38;
        task->actor = actor;
        task->state.first = init.first;
        task->ref = p->sub;
        task->f14 = 0;
        task->vt = D_006B1420;
        task->f1C = 0;
        task->state.second = init.second;
        old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, p->flag)) {
        if (p->flag) {
            next = D_00707D10;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else {
            copy = D_00707D40;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        }
        return func_00316174(p, arg);
    }
    if (func_003167BC(target)) {
        if (func_00221668(func_003167C8(target)))
            func_002EB0E8(1);
    }
    return 0;
}
