#include "common.h"

typedef struct {
    void *vt;
    char *actor;
    int pad[2];
    void *task;
    int pad2[3];
    f32 time;
} Action;

void *func_0030D19C(void *);
int func_0031773C(void *);
extern f32 D_00635488;
int func_00316174(void *, int);

int func_00562054(Action *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = func_0030D19C(actor);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
        p->time = 1.0f;
    } else if (p->time > 0.0f) {
        p->time = p->time - D_00635488;
    } else if (func_0031773C(actor)) {
        arg |= 2;
    }
    return func_00316174(p->task, arg);
}
