#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

extern "C" {
extern char D_006E3480[];
extern char D_006E3490[];
Name Octaword_fromText(const char *) throw();
}

struct Obj {
    Name n0;
    Name n20;
    Name n40;
    Name n60;
};

/* Start values for the settings of a phone in the stage: a receiver with the text readme.txt. */
extern "C" void PersonalPhoneEntitySettings_construct(Obj *self)
{
    self->n40 = Octaword_fromText(D_006E3480); //F
    self->n60 = Octaword_fromText(D_006E3490); //F
    self->n20 = Name(); //M
    self->n0 = Name(); //M
}
