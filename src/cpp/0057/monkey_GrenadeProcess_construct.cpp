#include "common.h"

struct Pair { int a, b; };
struct Owner;
struct State {
    void *table;
    Owner *owner;
    Pair action;
    int a, b;
    void *context;
    u8 gap[0x1C];
    float value;
};
extern "C" {
extern const Pair D_00708D60;
extern u8 monkey_GrenadeProcess_vtable[];
}

extern "C" void monkey_GrenadeProcess_construct(State *self, Owner *owner, void *context)
{
    self->owner = owner;
    Pair action = D_00708D60;
    self->value = -1.0f;
    self->b = 0;
    self->table = monkey_GrenadeProcess_vtable;
    self->action = action;
    self->context = context;
    self->a = 0;
}
