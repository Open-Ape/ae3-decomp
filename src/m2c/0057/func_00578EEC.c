#include "common.h"

void *func_0030E188(char *, void *);
int func_003161B8(void *, int, int, int);
void func_00311318(void *, int);

typedef struct {
    u8 pad0[4];
    char *actor;
    u8 pad8[8];
    void *task;
    u8 pad14[0xC];
    void *target;
} Action;

int func_00578EEC(Action *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = func_0030E188(actor, p->target);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        func_00311318(p->target, 0);
        return 2;
    }
    return 0;
}
