// Constructor of a placeholder class derived from C_006B1C60 (vtable D_006B2FE0): base built at the position
// D_0070EBB0, then three arguments stored, a flag that also sets the base state to 1, and fixed defaults.
#include "common.h"

struct Owner;

extern "C" {
extern u128 D_0070EBB0;
}

struct C_006B1C60 {
    u8 pad04[0x40];
    s32 f44;
    u8 pad48[0x70];
    u8 fB8;
    u8 padB9[0x6B];
    f32 f124;
    u8 pad128[0x3C];
    C_006B1C60(u128 p, Owner *o);
    virtual void key();
};

struct B_0059BFC4 : C_006B1C60 {
    u8 pad164[4];
    s32 f168;
    u8 flag;
    s32 f170;
    B_0059BFC4(Owner *o, s32 a, u8 f, s32 b);
    virtual void key2();
};

B_0059BFC4::B_0059BFC4(Owner *o, s32 a, u8 f, s32 b) : C_006B1C60(D_0070EBB0, o)
{
    f168 = a;
    f170 = b;
    flag = f;
    if (f)
        f44 = 1;
    f124 = 2.0f;
    fB8 = 2;
}
