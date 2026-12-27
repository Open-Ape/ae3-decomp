#include "common.h"

struct Pair { int a, b; };
struct Owner;
struct State {
    void *table;
    Owner *owner;
    Pair action;
    int a, b;
    void *context;
    u8 pad[4];
    int f20;
};
extern "C" {
extern const Pair monkey_ParryProcess_Step_BeginTurn;
extern u8 monkey_ParryProcess_vtable[];
}

extern "C" void monkey_ParryProcess_construct(State *self, Owner *owner, void *context)
{
    self->table = monkey_ParryProcess_vtable;
    self->owner = owner;
    Pair action = monkey_ParryProcess_Step_BeginTurn;
    self->action = action;
    self->a = 0;
    self->b = 0;
    self->context = context;
    self->f20 = 0;
}
