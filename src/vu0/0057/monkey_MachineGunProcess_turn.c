#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;

typedef float Vec __attribute__((vector_size(16)));

extern const State D_00708DD8;
void *monkeyProcess_createTurn(s32, s128, u8);
s128 senses_getTarget(void **);
s32 monkeyTask_update(void *, s32, u8, u8);
s32 monkeyProcess_update(void **, int);
void Puppet_setDirection(s32, s128);

int monkey_MachineGunProcess_turn(Action10 *p, int arg)
{
    char *actor = p->actor;
    void **target = *(void ***)(actor + 0x20);
    char *model = *(char **)(actor + 0x14);
    if (!p->task) {
        Vec end = (Vec)senses_getTarget(target);
        Vec start = *(Vec *)(model + 0x40);
        Vec delta = __builtin_mips5900_vsub(15, end, start, end);
        void *task = monkeyProcess_createTurn((s32)actor, (s128)delta, 1);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        *(_Bool *)(actor + 0x52) = 1;
        s128 point = senses_getTarget(target);
        *(s128 *)((char *)p + 0x20) = point;
        Vec end = (Vec)point;
        Vec start = *(Vec *)(model + 0x40);
        Vec delta = __builtin_mips5900_vsub(15, end, start, end);
        Puppet_setDirection((s32)model, (s128)delta);
        next = D_00708DD8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update((void **)p, arg);
    }
    return 0;
}
