#include "common.h"

struct Pair { void *a, *b; };
struct Owner;
struct State {
    void *table;
    Owner *owner;
    Pair action;
    void *a, *b;
    int f18, f1C;
};
extern "C" {
extern const Pair D_007081D8;
extern u8 monkey_FleeProcess_vtable[];
}

extern "C" void monkey_FleeProcess_construct(State *self, Owner *owner)
{
    self->table = monkey_FleeProcess_vtable;
    Pair action = D_007081D8;
    self->owner = owner;
    self->action = action;
    self->a = 0;
    self->b = 0;
    self->f18 = 0;
    self->f1C = 0;
}
