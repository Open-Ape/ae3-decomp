#include "common.h"

typedef struct {
    void *vt;
    char *actor;
    void *task;
    int pad;
    int arg;
} Action;

void *func_0030CACC(void *, int, int, int, int);
void func_00208470(int);
int func_00316174(void *, int);

int func_0057051C(Action *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = func_0030CACC(actor, p->arg, 0, 0, 0);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (*(f32 *)(actor + 0x44) <= 0.0f)
        func_00208470(1);
    return func_00316174(p->task, arg);
}
