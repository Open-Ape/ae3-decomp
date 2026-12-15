#include "common.h"
// func_005A5888: clears three counters, sets the owner's mode 0x40, then picks the handler by the owner's level
// (D_0070FF80 / D_0070FF88 are pointers to member functions) and tail-calls func_00351218.
struct X;
typedef void (X::*Fn)();
struct Owner {
    char pad0[0x48C];
    int f48C;
};
struct X {
    char pad0[0x20];
    Owner *owner;
    char pad24[8];
    Fn fn;
    int f34;
    f32 f38;
    int f3C;
    int f40;
};
extern const Fn D_0070FF80, D_0070FF88;
extern "C" {
int func_00351218(X *);
void func_00343848(Owner *);
f32 func_00345160(Owner *);
}
extern "C" int func_005A5888(X *self)
{
    Owner *o = self->owner;
    self->f38 = 0;
    o->f48C = 0x40;
    self->f3C = 0;
    self->f40 = 0;
    func_00343848(o);
    s32 hi = 0.98f <= func_00345160(self->owner) ? 2 : 0;
    if (hi == 0)
        self->fn = D_0070FF80;
    else
        self->fn = D_0070FF88;
    return func_00351218(self);
}
