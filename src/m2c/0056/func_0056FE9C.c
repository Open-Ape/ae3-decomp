#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    char pad[0x28];
    State state;
    void *task;
    int pad2;
    u8 flag;
} Action;
typedef struct { void *vt; char *actor; int a8; char pad[0x24]; int a30; } Task;

extern const State D_00707CD0;
extern const State D_00707D10;
extern char D_006B1440[];
void *_Znwj(unsigned);
void func_002EB0E8(int);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_0056FE9C(Action *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        Task *task = _Znwj(sizeof(Task));
        task->actor = actor;
        task->a8 = 0;
        task->vt = D_006B1440;
        task->a30 = 0;
        {
            void *old = p->task;
            if (old)
                (*(void (***)(void *))old)[1](old);
        }
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, p->flag)) {
        State next, copy;
        if (p->flag) {
            next = D_00707D10;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else {
            copy = D_00707CD0;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        }
        return func_00316174(p, arg);
    }
    func_002EB0E8(1);
    return 0;
}
