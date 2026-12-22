#include "common.h"

struct Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void Reset();
    u8 pad[0x30];
    s32 mode;
};

extern "C" {
s32 func_00292DDC(void);
void func_00292D74(void);
void func_00208260(s32);
}

extern "C" s32 func_0033D228(Obj *o)
{
    o->Reset();
#ifndef VERSION_SCPS_15096
    if (func_00292DDC())
        func_00292D74();
#endif
    s32 map[3] = { 0, 1, 1 };
    func_00208260(map[o->mode]);
    return 0;
}
