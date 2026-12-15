#include "common.h"

struct Name {
    u128 a, b;
};

struct Entry {
    u8 pad[0x72];
    u8 f72;
    u8 pad73[5];
    s32 timer;
    u8 IsOff() const { return !(f72 & 1); }
};

struct Obj {
    u8 pad[0x6F4];
    u32 flags;
};

extern "C" {
extern Name D_006F8FA0;
extern Name D_006F8FC0;
Entry *func_002BD32C(s32) throw();
void func_002BD3D8(const Name &, s32) throw();
}

extern "C" void func_002BCACC(Obj *self, s32 id)
{
    Entry *e = func_002BD32C(id);
    if (--e->timer >= 0)
        return;
    if (e->IsOff())
        return;
    if (self->flags & 0x4000000)
        func_002BD3D8(Name(D_006F8FA0), 2);
    else
        func_002BD3D8(Name(D_006F8FC0), 3);
}
