#include "common.h"
// func_005A66C4: resets the owner's state, picks the handler by the flag at +0x34
// (D_007100C0 = &X::func_005A6738, D_007100C8 = &X::func_005A699C) and tail-calls func_00351218.
struct X;
typedef void (X::*Fn)();
struct Owner {
    char pad0[0x48C];
    int f48C;
    char pad490[0x844 - 0x490];
    int f844;
    int pad848;
    int f84C;
    u8 f850;
    char pad851[0x8B8 - 0x851];
    int f8B8;
};
struct X {
    char pad0[0x20];
    Owner *owner;
    char pad24[8];
    Fn fn;
    bool f34;
    bool f35;
};
extern const Fn D_007100C0, D_007100C8;
extern "C" int func_00351218(X *);
static inline void SetFlag(Owner *o, s32 on) { o->f850 = on; }
extern "C" int func_005A66C4(X *self)
{
    Owner *o = self->owner;
    s32 one = 1;
    o->f48C = 0x40;
    o->f850 = one;
    o->f8B8 = 3;
    o->f844 = 0;
    if (o->f84C == one)
        o->f84C = 0;
    self->f35 = 0;
    if (self->f34 == 0)
        self->fn = D_007100C0;
    else
        self->fn = D_007100C8;
    return func_00351218(self);
}
