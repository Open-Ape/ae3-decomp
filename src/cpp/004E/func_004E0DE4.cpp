#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

struct Obj {
    Name names[6];
    s32 count;
    bool flag;
};

extern "C" void func_004E0DE4(Obj *self)
{
    self->count = 0;
    self->names[0] = Name();
    self->names[5] = Name();
    self->names[4] = Name();
    self->names[3] = Name();
    self->names[2] = Name();
    self->names[1] = Name();
    self->flag = false;
}
