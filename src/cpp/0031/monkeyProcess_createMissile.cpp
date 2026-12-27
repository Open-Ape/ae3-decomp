#include "common.h"

struct Pair { int x, y; };
struct State {
    void *table, *owner;
    Pair action;
    void *a;
    void *b;
    void *target;
    u8 pad[0xC];
    float value;
    int f2C;
};
extern Pair D_00708D30;
extern u8 monkey_MissileProcess_vtable[];

extern "C" State *monkeyProcess_createMissile(void *owner, void *target)
{
    State *p = new State;
    p->a = 0;
    Pair action;
    __builtin_memcpy(&action, &D_00708D30, sizeof(action));
    p->owner = owner;
    p->b = 0;
    p->target = target;
    p->table = monkey_MissileProcess_vtable;
    p->action = action;
    p->value = -1.0f;
    p->f2C = 0;
    return p;
}
