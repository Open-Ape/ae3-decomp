#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};
struct Args { u8 pad[0x48]; Name *names; s32 count; };
struct Owner { void *table, *owner; s32 a, b; Name name; void *link; };

extern "C" u8 D_006B12E0[];
extern "C" void func_0056CAC0(Owner *self, void *owner, Args *args)
{
    self->owner = owner;
    self->a = 0;
    self->b = 0;
    self->table = D_006B12E0;
    self->link = 0;
    if (args && args->count > 0)
        self->name = args->names[0];
    else
        self->name = Name();
}
