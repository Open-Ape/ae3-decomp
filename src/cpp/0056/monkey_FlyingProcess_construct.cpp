#include "common.h"

struct Pair { int a, b; };
struct Owner;
struct State {
    void *table;
    Owner *owner;
    Pair action;
    void *a, *b;
    u8 pad[4];
    int f1C;
    u8 gap[0x10];
    bool flag;
};
extern "C" {
extern const Pair monkey_FlyingProcess_Step_Wander;
extern u8 monkey_FlyingProcess_vtable[];
}

/* Prepares the behaviour of a flying monkey, which begins with calm wandering. */
extern "C" void monkey_FlyingProcess_construct(State *self, Owner *owner)
{
    Pair action = monkey_FlyingProcess_Step_Wander;
    self->a = 0;
    self->b = 0;
    self->owner = owner;
    self->table = monkey_FlyingProcess_vtable;
    self->f1C = 0;
    self->action = action;
    self->flag = false;
}
