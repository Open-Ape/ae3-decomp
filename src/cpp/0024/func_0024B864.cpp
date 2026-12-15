// func_0024B864 / func_0024B8C8: constructor (C2 / C1) of the class whose vtable is at 0x006AF300 (vptr 0x006AF308);
// it registers itself with a shared C_006AF320 held in a function-local static.
#include "common.h"

struct C_006AF320 {
    C_006AF320() : unk4(0) {}
    virtual void f0();
    s32 unk4;
};

struct C_006AF300;
extern "C" void func_0050838C(C_006AF320 *, C_006AF300 *);

struct C_006AF300 {
    C_006AF300();
    virtual void f0();
    s32 unk4;
    s32 unk8;
    bool unkC;
    static C_006AF320 &Shared()
    {
        static C_006AF320 s;
        return s;
    }
};

C_006AF300::C_006AF300() : unk4(0), unk8(0), unkC(false)
{
    func_0050838C(&Shared(), this);
}
