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
extern u8 D_006B0CD0[];
}

extern "C" void func_00559324(State *self, Owner *owner, void *context)
{
    self->table = D_006B0CD0;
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
