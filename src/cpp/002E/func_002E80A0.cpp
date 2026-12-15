#include "common.h"

struct Obj {
    u8 pad[0x6F4];
    u32 flags;
};

extern "C" {
void func_002E75C4(Obj *, bool);
void func_002E6CFC(Obj *, bool);
void func_002E6B60(Obj *, bool);
void func_002E68F4(Obj *, bool);
}

extern "C" void func_002E80A0(Obj *o, bool on)
{
    u32 flags = o->flags;

    if ((bool)(flags & 1))
        func_002E75C4(o, on);
    else if (flags & 0x400000)
        func_002E6CFC(o, on);
    else if (flags & 0x2000)
        func_002E6B60(o, on);
    else
        func_002E68F4(o, on);
}
