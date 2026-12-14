// Constructor of a state machine owner (vtable D_006A78F8) with an embedded link (vtable D_006A7950) and two
// shared state objects, each a function-local static of an inline accessor (vtables D_006A6AA8 and D_006A6A80).
// Retail keeps both constructor copies: the base-object one (C2) at 0x0017EC24 and the complete-object one (C1)
// at 0x0017ECBC.
// Needed for the match: the shared states are real function-local statics (the compiler's own guard code; a
// hand-written guard test schedules the pointer store differently).
#include "common.h"
extern "C" char D_006A7950[];
struct C_006A6AA0 {
    virtual void key();
};
struct C_006A6A78 {
    virtual void key();
};
inline C_006A6AA0 *GetD_0072CAF8()
{
    static C_006A6AA0 s;
    return &s;
}
inline C_006A6A78 *GetD_0072CB10()
{
    static C_006A6A78 s;
    return &s;
}
struct C_006A78F0 {
    s32 f4;
    void *linkVt;
    void *owner;
    s32 f10;
    C_006A6AA0 *a;
    C_006A6A78 *b;
    u8 pad1C[0xC];
    bool f28, f29;
    C_006A78F0();
    virtual void key();
};

C_006A78F0::C_006A78F0()
{
    f4 = 0;
    f10 = 0;
    f28 = false;
    f29 = false;
    owner = this;
    linkVt = D_006A7950;
    a = GetD_0072CAF8();
    b = GetD_0072CB10();
}
