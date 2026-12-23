#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    char pad[0x20];
    u128 a;
    u128 b;
} Target;
typedef struct {
    void *vt;
    char *actor;
    State state;
    char pad[8];
    Target *target;
    char pad2[4];
    char sub[8];
    int f28;
    int f2C;
} Action;

extern const State D_00707638;
int EntityHandle_isValid(void *);
void func_00276234(void *, u128 *);
void func_00276538(void *, u128);
int func_00316174(void *, int);

int func_0056D4F4(Action *p, int arg)
{
    State tmp, next, copy;
    if (p->f28 == 0 && !EntityHandle_isValid(p->sub) && p->target) {
        void *obj = *(void **)(p->actor + 0x14);
        u128 pos = p->target->a;
        func_00276234(obj, &pos);
        func_00276538(obj, p->target->b);
    }
    p->f2C = 0;
    tmp = D_00707638;
    next = tmp;
    p->state.first = next.first;
    copy.first = next.first;
    p->state.second = next.second;
    copy.second = next.second;
    return func_00316174(p, arg);
}
