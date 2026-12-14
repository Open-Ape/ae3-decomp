#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;

typedef float Vec __attribute__((vector_size(16)));

extern const State D_00708F38;
void *func_0030C21C(s32, s128, u8);
s128 func_003167D4(void **);
s32 func_003161B8(void *, s32, u8, u8);
s32 func_00316174(void **, int);
void func_00276538(s32, s128);

int func_0057E694(Action10 *p, int arg)
{
    char *actor = p->actor;
    void **target = *(void ***)(actor + 0x20);
    char *model = *(char **)(actor + 0x14);
    if (!p->task) {
        Vec end = (Vec)func_003167D4(target);
        Vec start = *(Vec *)(model + 0x40);
        Vec delta = __builtin_mips5900_vsub(15, end, start, end);
        void *task = func_0030C21C((s32)actor, (s128)delta, 1);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        *(_Bool *)(actor + 0x52) = 1;
        s128 point = func_003167D4(target);
        *(s128 *)((char *)p + 0x20) = point;
        Vec end = (Vec)point;
        Vec start = *(Vec *)(model + 0x40);
        Vec delta = __builtin_mips5900_vsub(15, end, start, end);
        func_00276538((s32)model, (s128)delta);
        next = D_00708F38;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174((void **)p, arg);
    }
    return 0;
}
