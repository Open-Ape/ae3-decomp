#include "common.h"

struct Pair { int a, b; };
struct Owner;
struct State {
    void *table;
    Owner *owner;
    Pair action;
    void *a, *b;
    u8 pad[4];
    int f1C;
    u8 gap[0x10];
    bool flag;
};
extern "C" {
extern const Pair D_00706FF8;
extern u8 D_006B11A0[];
}

extern "C" void func_005698F8(State *self, Owner *owner)
{
    Pair action = D_00706FF8;
    self->a = 0;
    self->b = 0;
    self->owner = owner;
    self->table = D_006B11A0;
    self->f1C = 0;
    self->action = action;
    self->flag = false;
}
