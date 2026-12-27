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

extern const State monkey_HangingProcess_Step_Wait;
int EntityHandle_isValid(void *);
void Puppet_setPosition(void *, u128 *);
void Puppet_setDirection(void *, u128);
int monkeyProcess_update(void *, int);

/* First step of a hanging monkey: without a thing to hang on, it is put at the place of its path sequence; then it
 * waits. */
int monkey_HangingProcess_takePlace(Action *p, int arg)
{
    State tmp, next, copy;
    if (p->f28 == 0 && !EntityHandle_isValid(p->sub) && p->target) {
        void *obj = *(void **)(p->actor + 0x14);
        u128 pos = p->target->a;
        Puppet_setPosition(obj, &pos);
        Puppet_setDirection(obj, p->target->b);
    }
    p->f2C = 0;
    tmp = monkey_HangingProcess_Step_Wait;
    next = tmp;
    p->state.first = next.first;
    copy.first = next.first;
    p->state.second = next.second;
    copy.second = next.second;
    return monkeyProcess_update(p, arg);
}
