// Constructor of a named node (vtable D_006B5648): clears its state and keeps the name. Retail keeps both
// constructor copies: the base-object one (C2) at 0x00378100 and the complete-object one (C1) at 0x00378148.
#include "common.h"

struct Name {
    u128 a, b;
};

struct C_006B5640 {
    s32 f4;
    bool f8, f9, fA;
    s32 fC;
    s32 f10;
    s32 f14;
    Name name;
    C_006B5640(Name n);
    virtual void key();
};

C_006B5640::C_006B5640(Name n)
{
    name = n;
    f8 = false;
    f9 = false;
    fA = false;
    f4 = 0;
    fC = 0;
    f14 = 0;
    f10 = 0;
}
