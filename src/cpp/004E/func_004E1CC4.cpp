#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

extern "C" void func_00379864(void *) throw();

struct Obj {
    bool b0;
    Name n10;
    Name n30;
    Name n50;
    Name n70;
    Name n90;
    u8 b0pad[0x70];
    u8 m120[0x70];
    u8 m190[0x70];
    u8 m200[0x70];
    u8 m270[0x70];
};

extern "C" void func_004E1CC4(Obj *self)
{
    func_00379864((u8 *)self + 0xB0);
    func_00379864(self->m120);
    func_00379864(self->m190);
    func_00379864(self->m200);
    func_00379864(self->m270);
    self->b0 = true;
    self->n90 = Name();
    self->n70 = Name();
    self->n50 = Name();
    self->n30 = Name();
    self->n10 = Name();
}
