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
extern u8 D_006B0F20[];
}

extern "C" void func_0055FC0C(State *self, Owner *owner, int start, int end)
{
    self->table = D_006B0F20;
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
