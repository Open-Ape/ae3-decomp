#include "common.h"

struct Name {
    s128 v[2];
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};

extern "C" {
extern s32 D_00649300;
extern u8 D_006493A0[];
u64 *func_003B2618(void *, s32, s32, s32, s32, void *, Name, s32);
}

struct Obj {
    u8 pad0[0x10];
    Name name;
};

extern "C" u64 *func_00505EE0(Obj *self, void *target)
{
    s32 g = D_00649300;
    return func_003B2618(target, g, 0, 2, 0, D_006493A0, self->name, 0);
}
