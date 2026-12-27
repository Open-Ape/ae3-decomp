#include "common.h"

struct Pair { int a, b; };
struct Target { u8 pad[0x50]; s128 key; };
struct Owner { u8 pad[0x14]; Target *target; };
struct State {
    void *table;
    Owner *owner;
    Pair action;
    int a, b;
    int start, end;
    s128 key;
    int f30;
    u8 gap[4];
    bool flag;
};
extern "C" {
extern const Pair D_00705440;
extern u8 monkey_DanceWaitProcess_vtable[];
}

/* Constructor: keeps the path sequences for waiting and for alarm and the direction in which the monkey stands. */
extern "C" void monkey_DanceWaitProcess_construct(State *self, Owner *owner, int start, int end)
{
    self->table = monkey_DanceWaitProcess_vtable;
    Pair action = D_00705440;
    self->owner = owner;
    self->action = action;
    self->a = 0;
    self->b = 0;
    self->f30 = 0;
    self->start = start;
    self->end = end;
    self->key = owner->target->key;
    self->flag = false;
}
