#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

extern "C" void func_004E1D44(void *);

struct Obj {
    u8 pad0[0x60];
    bool b60;
    bool b61;
    u8 pad62[0xE];
    Name n70;
    bool b90;
    u8 pad91[0xF];
    u8 sub[0xB0];
    Name n150;
};

extern "C" void func_004E16AC(Obj *self)
{
    func_004E1D44(self->sub);
    self->b60 = false;
    self->b61 = false;
    self->n150 = Name();
    self->n70 = Name();
    self->b90 = false;
}
