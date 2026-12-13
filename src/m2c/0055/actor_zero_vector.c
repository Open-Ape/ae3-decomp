#include "m2c_ee_packed.h"
void func_003103A8(void *, int);

/* Keep the EE stack copies and flag reset in their observed store order. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    char pad[8];
    volatile State state;
    void *task;
} Action18;

extern const State D_00704E40;
void *func_00310E68(void *, s128);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_0055D9E4(Action18 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        func_003103A8(actor, 2);
        void *task = func_00310E68(actor, m2c_ee_vec4_bits(0, 0, 0, 0));
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        volatile State copy, next;
        next.first = D_00704E40.first;
        next.second = D_00704E40.second;
        copy.first = D_00704E40.first;
        copy.second = D_00704E40.second;
        *((volatile unsigned char *)p + 0x20) = 0;
        p->state.first = D_00704E40.first;
        p->state.second = D_00704E40.second;
        return func_00316174(p, arg);
    }
    return 0;
}
