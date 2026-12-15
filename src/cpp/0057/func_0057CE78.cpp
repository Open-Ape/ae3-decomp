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
extern const Pair D_00708D50;
extern u8 D_006B18C0[];
}

extern "C" void func_0057CE78(State *self, Owner *owner, Target *context)
{
    self->table = D_006B18C0;
    self->owner = owner;
    Pair action = D_00708D50;
    self->action = action;
    self->a = 0;
    self->b = 0;
    self->context = context;
    self->value = -1.0f;
    self->index = (int)context->frame;
    self->state = 0;
}
