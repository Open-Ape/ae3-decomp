#include "common.h"

typedef struct {
    void *vt;
    char *actor;
    void *task;
    int pad;
    char *target;
} Action;

u128 senses_getTarget(void *);
void Puppet_setDirection(void *, u128);
struct Name;
void *monkeyProcess_createAction(void *, const struct Name *, const struct Name *);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

typedef float Vec __attribute__((vector_size(16)));

/* Runs the guard of a monkey, then turns it to its enemy and runs the counterattack that belongs to the guard. */
int monkey_GuardProcess_update(Action *p, int arg)
{
    char *actor = p->actor;
    char *obj = *(char **)(actor + 0x14);
    int r;
    if (!p->task) {
        void *task;
        Vec a = (Vec)senses_getTarget(*(void **)(actor + 0x20));
        Vec b = *(Vec *)(obj + 0x40);
        Puppet_setDirection(obj, (u128)__builtin_mips5900_vsub(15, a, b, a));
        task = monkeyProcess_createAction(actor, (const struct Name *)(p->target + 0x40), (const struct Name *)(p->target + 0x20));
        {
            void *old = p->task;
            if (old)
                (*(void (***)(void *))old)[1](old);
        }
        p->task = task;
        p->target = 0;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        if (p->target)
            r = monkeyProcess_update(p, arg);
        else
            r = 2;
    } else {
        r = 0;
    }
    return r;
}
