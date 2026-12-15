#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

extern "C" void func_00379864(void *) throw();

struct Obj {
    u8 base[0x70];
    Name n70;
    Name n90;
    Name nB0;
    Name nD0;
    u8 padF0[0x20];
    s32 i110;
    u8 pad114[0xC];
    Name n120;
};

extern "C" void func_004E059C(Obj *self)
{
    func_00379864(self);
    self->nD0 = Name();
    self->n90 = Name();
    self->n70 = Name();
    self->nB0 = Name();
    self->n120 = Name();
    self->i110 = 0;
}
