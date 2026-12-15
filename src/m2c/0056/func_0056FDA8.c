#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    char pad[0x28];
    State state;
    void *task;
    int pad3C;
    u8 flag;
} Action;

extern const State D_00707D10;
extern const State D_00707D30;
void *func_0030D0DC(void *);
int func_003161B8(void **, int, int, int);
void func_002EB0E8(int);
int func_00316174(void *, int);

int func_0056FDA8(Action *p, int arg)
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
        State next, copy;
        if (p->flag) {
            next = D_00707D10;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else {
            copy = D_00707D30;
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
