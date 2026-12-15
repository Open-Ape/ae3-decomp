#include "common.h"

typedef struct { int first, second; } State;
typedef struct { void *obj; int w[9]; } Timer;
typedef struct { s128 a, b; } Name;
typedef struct {
    void *vt;
    char *actor;
    State state;
    int pad10[2];
    char *param;
    Timer timer;
    _Bool done;
} Action44;

typedef float Vec __attribute__((vector_size(16)));

extern const State D_00704BB0;
extern const Name D_00704B90;
u8 func_00275ED4(void *, s32);
s128 func_003167D4(void **);
void func_00276538(void *, s128);
Timer func_003138C4(void *, void *, f32);
s32 func_00362178(Name *);
s32 func_00313A88(Timer *);
s32 func_00316174(void **, int);

int func_00559460(Action44 *p, int arg)
{
    char *actor = p->actor;
    Timer *timer = &p->timer;
    char *model = *(char **)(actor + 0x14);
    if (!p->timer.obj) {
        if (!func_00275ED4(model, 0))
            return 2;
        {
            Vec end = (Vec)func_003167D4(*(void ***)(actor + 0x20));
            Vec start = *(Vec *)(model + 0x40);
            Vec delta = __builtin_mips5900_vsub(15, end, start, end);
            func_00276538(model, (s128)delta);
        }
        {
            Timer t = func_003138C4(model, p->param + 0x20, *(f32 *)(p->param + 0x80));
            *timer = t;
        }
        {
            Name n = D_00704B90;
            func_00362178(&n);
        }
        return 0;
    } else {
        if (!func_00313A88(timer))
            return 0;
        if (p->done) {
            State copy, next;
            p->timer.obj = 0;
            next = D_00704BB0;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
            return func_00316174((void **)p, arg);
        }
        return 2;
    }
}
