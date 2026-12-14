// Constructor of C_006B6A30: after the base part it clears its vector and counter and allocates an empty string.
// Retail keeps both constructor copies: the base-object one (C2) at 0x0038259C and the complete-object one (C1) at
// 0x003825E8.
#pragma interface
#include "common.h"

typedef unsigned int size_t;

extern "C" {
void *func_0041B800(size_t) throw();
}

struct B_00381724 {
    B_00381724() throw();
    virtual void slot_0();
    virtual void slot_4();
    virtual void slot_8();
    virtual ~B_00381724();
    void *f4;
};

struct Flag_0038259C {
    s8 v;
    static void *operator new(size_t n) { return func_0041B800(n); }
};

struct C_006B6A30 : B_00381724 {
    C_006B6A30();
    virtual ~C_006B6A30();
    Flag_0038259C *field_8;
    u128 f10;
    s32 f20;
};

C_006B6A30::C_006B6A30()
{
    f20 = 0;
    f10 = 0;
    field_8 = new Flag_0038259C();
}
