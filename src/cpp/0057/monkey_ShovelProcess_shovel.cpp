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
extern "C" char monkey_ShovelSnowProcess_vtable[];
extern "C" void *_Znwj(unsigned);
extern "C" void monkeyBody_setMood(void *, int);
extern "C" int monkeyTask_update(void **, int, int, int);
extern "C" int monkeyProcess_update(void *, int);

/* First step of a shoveling monkey: throws one load of snow after the other until it is hit. */
extern "C" int monkey_ShovelProcess_shovel(Action *p, int arg)
{
    char *actor = p->actor;
    int r;
    if (!p->task) {
        Task *task;
        monkeyBody_setMood(actor, 0);
        task = (Task *)_Znwj(sizeof(Task));
        task->vt = monkey_ShovelSnowProcess_vtable;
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
    if (monkeyTask_update(&p->task, arg, 0, p->flag)) {
        if (p->flag) {
            State copy, next;
            next = D_00708828;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        }
        r = monkeyProcess_update(p, arg);
    } else {
        r = 0;
    }
    return r;
}
