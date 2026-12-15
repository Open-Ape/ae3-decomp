// func_0027DCB8 / func_0027DCF0: constructor (C2 / C1) of the class whose vtable is at 0x006AF750 (vptr 0x006AF758)
#include "common.h"

struct Entry_0027DCB8 {
    u64 a;
    u64 b;
};

struct C_006AF750 {
    C_006AF750();
    virtual void f0();
    s32 pad4;
    Entry_0027DCB8 e[17];
    s32 unk118;
};

C_006AF750::C_006AF750()
{
    s32 i = 0;
loop:
    {
        Entry_0027DCB8 *q = e;
        q[i].a = 0;
        q[i].b = 0;
    }
    i++;
    if (i < 17) {
        goto loop;
    }
    unk118 = 0;
}
