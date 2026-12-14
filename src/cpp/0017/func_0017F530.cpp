// Constructor (vtable D_006A77F0): a matrix, two cleared fields and the idle state object, the function-local
// static of an inline accessor (vtable D_006A6AA8). Retail keeps both constructor copies: the base-object one (C2)
// at 0x0017F530 and the complete-object one (C1) at 0x0017F5A4.
#include "common.h"
struct Matrix {
    u128 row[4];
    Matrix() throw();
};
struct C_006A6AA0 {
    virtual void key();
};
inline C_006A6AA0 *GetD_0072C920()
{
    static C_006A6AA0 s;
    return &s;
}
struct C_006A77E8 {
    s32 f4;
    C_006A6AA0 *state;
    u8 padC[0x14];
    Matrix matrix;
    u8 pad60[0x20];
    s32 f80;
    bool f84;
    C_006A77E8();
    virtual void key();
};

C_006A77E8::C_006A77E8() : f4(0), f80(0), f84(false)
{
    state = GetD_0072C920();
}
