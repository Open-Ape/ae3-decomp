#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};
struct Args { u8 pad[0x48]; Name *names; s32 count; };
struct Owner { void *table, *owner; s32 a, b; Name name; void *link; };

extern "C" u8 monkey_AirborneProcess_vtable[];
/* Prepares a monkey that arrives in the air and keeps the name of the object that carries it. */
extern "C" void monkey_AirborneProcess_construct(Owner *self, void *owner, Args *args)
{
    self->owner = owner;
    self->a = 0;
    self->b = 0;
    self->table = monkey_AirborneProcess_vtable;
    self->link = 0;
    if (args && args->count > 0)
        self->name = args->names[0];
    else
        self->name = Name();
}
