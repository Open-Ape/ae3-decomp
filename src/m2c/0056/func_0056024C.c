#include "common.h"

typedef struct { int first, second; } State;
typedef struct { int pad[5]; int motion; int reserved[2]; void **control; } Actor;
typedef struct { void *vt; Actor *actor; State state; void *task; int pad[3]; s128 value; } Action;
typedef struct { void *vt; Actor *actor; int pad[10]; float scale; int tail[3]; } Task;
extern const State D_00705480;
extern char D_006B0F40[];
void *_Znwj(unsigned);
void func_003103A8(void *, int);
void func_003167E0(void **, int);
void func_00276538(int, s128);
int func_003161B8(void *, int, u8, u8);
int func_00316174(void **, int);

int func_0056024C(Action *p, int arg)
{
    Actor *actor = p->actor;
    if (!p->task) {
        func_003103A8(actor, 0);
        func_003167E0(actor->control, 0);
        int motion = actor->motion;
        func_00276538(motion, p->value);
        Task *task = _Znwj(sizeof(Task));
        task->actor = actor;
        task->vt = D_006B0F40;
        task->scale = -1.0f;
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_00705480;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174((void **)p, arg);
    }
    return 0;
}
