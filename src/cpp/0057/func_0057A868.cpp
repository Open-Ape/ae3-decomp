#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
    int pad14;
    int a18;
    char pad1C[0x14];
    f32 value;
    bool flag;
} Action;
typedef struct { void *vt; char *actor; int a8; f32 value; int pad10[2]; f32 f18; bool b1C; } Task;

extern "C" const State D_00708828;
extern "C" char D_006B17E0[];
extern "C" void *_Znwj(unsigned);
extern "C" void func_003103A8(void *, int);
extern "C" int func_003161B8(void **, int, int, int);
extern "C" int func_00316174(void *, int);

extern "C" int func_0057A868(Action *p, int arg)
{
    char *actor = p->actor;
    int r;
    if (!p->task) {
        Task *task;
        func_003103A8(actor, 0);
        task = (Task *)_Znwj(sizeof(Task));
        task->vt = D_006B17E0;
        task->actor = actor;
        task->a8 = p->a18;
        task->value = p->value;
        task->b1C = 0;
        task->f18 = -1.0f;
        {
            void *old = p->task;
            if (old)
                (*(void (***)(void *))old)[1](old);
        }
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, p->flag)) {
        if (p->flag) {
            State copy, next;
            next = D_00708828;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        }
        r = func_00316174(p, arg);
    } else {
        r = 0;
    }
    return r;
}
