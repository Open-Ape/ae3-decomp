#include "common.h"

typedef struct {
    void *vt;
    char *actor;
    void *task;
    int pad;
    char *target;
} Action;

u128 func_003167D4(void *);
void func_00276538(void *, u128);
struct Name;
void *func_0030E1DC(void *, const struct Name *, const struct Name *);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

typedef float Vec __attribute__((vector_size(16)));

int func_0056C084(Action *p, int arg)
{
    char *actor = p->actor;
    char *obj = *(char **)(actor + 0x14);
    int r;
    if (!p->task) {
        void *task;
        Vec a = (Vec)func_003167D4(*(void **)(actor + 0x20));
        Vec b = *(Vec *)(obj + 0x40);
        func_00276538(obj, (u128)__builtin_mips5900_vsub(15, a, b, a));
        task = func_0030E1DC(actor, (const struct Name *)(p->target + 0x40), (const struct Name *)(p->target + 0x20));
        {
            void *old = p->task;
            if (old)
                (*(void (***)(void *))old)[1](old);
        }
        p->task = task;
        p->target = 0;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        if (p->target)
            r = func_00316174(p, arg);
        else
            r = 2;
    } else {
        r = 0;
    }
    return r;
}
