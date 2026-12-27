#include "common.h"

struct Obj {
    virtual ~Obj();
};
struct Fn { s32 function, delta; };
struct X {
    const void *vt;
    void *owner;
    int arg8;
    int argC;
    Fn fn;
    Obj *h;
    void *w1C; /* type is a guess: not an int (its clear does not alias the int stores) */
    bool b20;
    u8 pad21[0xF];
    u128 q30;
    u128 q40;
    void *w50; /* type is a guess, as w1C */
    u8 pad54[0xC];
    u128 q60;
    u64 id;
};
extern u64 D_006A2F28;
extern const Fn D_00704E40;
extern const u8 monkey_CityProcess_vtable[];
extern "C" Obj *monkeyProcess_createNormal(void *, int, int, int, int);
/* Prepares the behaviour named city, which at first runs the normal behaviour with the given path sequences. */
extern "C" void monkey_CityProcess_construct(X *self, void *owner, int name, int a, int b)
{
    u64 id;
    Fn f; /* by-value copy of the handler constant, kept on the stack as in the original */
    self->owner = owner;
    self->arg8 = a;
    self->vt = monkey_CityProcess_vtable;
    id = D_006A2F28++;
    self->argC = b;
    self->q30 = 0;
    f.function = D_00704E40.function;
    f.delta = D_00704E40.delta;
    self->q40 = 0;
    self->h = 0;
    self->w1C = 0;
    self->b20 = 0;
    self->fn.delta = D_00704E40.delta;
    self->fn.function = D_00704E40.function;
    self->w50 = 0;
    self->q60 = 0;
    self->id = id;
    Obj *n = monkeyProcess_createNormal(owner, name, a, b, 0);
    delete self->h;
    self->h = n;
}
