#include "common.h"

struct Pair { int a, b; };
struct Owner;
struct State {
    void *table;
    Owner *owner;
    Pair action;
    void *a, *b;
    void *context;
    int f1C;
    u8 gap[0x24];
    u8 flag;
    int f48;
};
extern "C" {
extern const Pair D_00704B78;
extern u8 monkey_NetProcess_vtable[];
}

/* Prepares an attack with the net; nobody is caught yet, and it begins with the turn to the target. */
extern "C" void monkey_NetProcess_construct(State *self, Owner *owner, void *context)
{
    self->table = monkey_NetProcess_vtable;
    self->owner = owner;
    Pair action = D_00704B78;
    self->action = action;
    self->a = 0;
    self->b = 0;
    self->context = context;
    self->f1C = 0;
    self->flag = false;
    self->f48 = 0;
}
