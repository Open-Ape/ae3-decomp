#include "common.h"
struct X;
typedef void (X::*Fn)();
struct Owner {
    char pad0[0x48C];
    int f48C;
    char pad490[0x3B0];
    int f840;
};
struct X {
    char pad0[0x20];
    Owner *owner;
    char pad24[8];
    Fn fn;
    int f34;
    f32 f38;
    int f3C;
    u64 f40;
};
extern u64 D_006A2F28;
extern const Fn D_0070E8E8, D_0070E8F0;
extern "C" {
int func_00351218(X *);
void func_00344798(Owner *);
f32 func_00345160(Owner *);
}
extern "C" int func_0059AF10(X *self)
{
    Owner *o = self->owner;
    o->f48C = 0x2040;
    o->f840 = 19;
    func_00344798(o);
    self->f38 = 0.0f;
    self->f34 = 0;
    self->f3C = 8;
    /* matching device: keep the old serial separate from the incremented value. */
    register u64 serial asm("t7") = D_006A2F28++;
    __asm__("" : "+r"(serial));
    self->f40 = serial;
    s32 hi = 0.9f <= func_00345160(o) ? 1 : 0;
    if (hi)
        self->fn = D_0070E8E8;
    else
        self->fn = D_0070E8F0;
    return func_00351218(self);
}
