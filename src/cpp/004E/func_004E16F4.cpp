#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

extern "C" {
extern char D_006E3480[];
extern char D_006E3490[];
Name func_0035AB88(const char *) throw();
}

struct Obj {
    Name n0;
    Name n20;
    Name n40;
    Name n60;
};

extern "C" void func_004E16F4(Obj *self)
{
    self->n40 = func_0035AB88(D_006E3480); //F
    self->n60 = func_0035AB88(D_006E3490); //F
    self->n20 = Name(); //M
    self->n0 = Name(); //M
}
