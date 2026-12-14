// Constructor of a 0x80-byte record that registers itself with a shared registry (vtable D_006AF338), the
// function-local static of an inline accessor. Retail keeps both constructor copies: the base-object one (C2) at
// 0x0024BA80 and the complete-object one (C1) at 0x0024BB00.
#include "common.h"
struct B_0024BA80;
struct C_006AF330 {
    s32 f4;
    C_006AF330() : f4(0) {}
    virtual void key();
    void Add(B_0024BA80 *item) __asm__("func_0050850C");
};
inline C_006AF330 *GetD_0072D440()
{
    static C_006AF330 s;
    return &s;
}
struct B_0024BA80 {
    s32 f0, f4, f8, fC;
    u8 pad10[4];
    s32 f14, f18, f1C, f20, f24, f28;
    u8 pad2C[0x24];
    s32 f50;
    u8 pad54[0x28];
    bool f7C;
    B_0024BA80();
};

B_0024BA80::B_0024BA80()
{
    f0 = 0;
    f4 = 0;
    f8 = 0;
    fC = -1;
    f14 = -1;
    f18 = -1;
    f1C = 0;
    f20 = 0;
    f24 = 0;
    f28 = 0;
    f50 = 0;
    f7C = true;
    GetD_0072D440()->Add(this);
}
