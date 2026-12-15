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
extern const Pair D_00707F10;
extern u8 D_006B1500[];
}

extern "C" void func_00571E44(State *self, Owner *owner, void *context)
{
    self->table = D_006B1500;
    self->owner = owner;
    Pair action = D_00707F10;
    self->action = action;
    self->a = 0;
    self->b = 0;
    self->context = context;
    self->f20 = 0;
}
