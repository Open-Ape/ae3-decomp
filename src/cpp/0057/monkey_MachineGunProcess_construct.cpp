#include "common.h"

struct Pair { void *a, *b; };
struct Owner;
struct Target { u8 pad[0xE4]; float frame; };
struct State {
    void *table;
    Owner *owner;
    Pair action;
    void *a, *b;
    Target *context;
    u8 pad[0x18];
    float value;
    int index, state;
};
extern "C" {
extern const Pair monkey_MachineGunProcess_Step_Turn;
extern u8 monkey_MachineGunProcess_vtable[];
}

extern "C" void monkey_MachineGunProcess_construct(State *self, Owner *owner, Target *context)
{
    self->table = monkey_MachineGunProcess_vtable;
    self->owner = owner;
    Pair action = monkey_MachineGunProcess_Step_Turn;
    self->action = action;
    self->a = 0;
    self->b = 0;
    self->context = context;
    self->value = -1.0f;
    self->index = (int)context->frame;
    self->state = 0;
}
