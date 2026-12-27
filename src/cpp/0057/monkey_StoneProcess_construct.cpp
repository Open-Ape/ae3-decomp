#include "common.h"

struct Pair { int a, b; };
struct Owner;
struct State {
    void *table;
    Owner *owner;
    Pair action;
    void *a, *b;
    void *context;
    u8 gap[0x1C];
    float value;
};
extern "C" {
extern const Pair D_00708D70;
extern u8 monkey_StoneProcess_vtable[];
}

extern "C" void monkey_StoneProcess_construct(State *self, Owner *owner, void *context)
{
    Pair action = D_00708D70;
    self->table = monkey_StoneProcess_vtable;
    self->action = action;
    self->owner = owner;
    self->a = 0;
    self->b = 0;
    self->context = context;
    self->value = -1.0f;
}
