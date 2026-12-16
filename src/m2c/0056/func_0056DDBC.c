#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    int f8;
    int fC;
    u8 pad10[0x28];
    int f38;
} Task;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
    u8 pad14[0x18];
    int f2C;
    u8 pad30[0x24];
    int h;
    u8 ready;
    u8 flag;
} Action;
extern const State D_00707640;
extern const State D_00707678;
extern u8 D_006B1360[];
void *_Znwj(unsigned);
char *func_003112B4(char *);
int func_00317AB8(int);
void *func_0030FF80(char *);
void func_00311318(int, int);
void func_0056E2A0(Action *);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_0056DDBC(Action *p, int arg)
{
    char *actor = p->actor;
    State tmp, next, copy;
    if (!p->task) {
        Task *task;
        void *old;
        int v;
        p->h = (int)func_0030FF80(actor);
        task = _Znwj(0x3C);
        v = func_00317AB8((int)func_003112B4((char *)p->h));
        task->actor = actor;
        task->f8 = v;
        task->vt = D_006B1360;
        task->fC = 0;
        task->f38 = 0;
        old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, p->flag)) {
        func_00311318(p->h, 0);
        if (p->flag) {
            if (p->ready) {
                p->f2C = 0;
                tmp = D_00707640;
                next = tmp;
                p->state.first = next.first;
                copy.first = next.first;
                p->state.second = next.second;
                copy.second = next.second;
                return func_00316174(p, arg);
            }
            return 2;
        } else {
            p->f2C = 0;
            copy = D_00707678;
            next = copy;
            p->state.first = next.first;
            tmp.first = next.first;
            p->state.second = next.second;
            tmp.second = next.second;
            return func_00316174(p, arg);
        }
    }
    func_0056E2A0(p);
    return 0;
}
