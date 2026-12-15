#pragma interface
#include "common.h"

extern "C" void func_0020B3B8(void *) throw();

struct Handle {
    s32 data[2];
};

struct B_00103CE8 {
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void b7();
    virtual void b8();
    virtual void b9();
    virtual void b10();
    virtual void b11();
    virtual void b12();
    virtual void b13();
    virtual void b14();
    virtual ~B_00103CE8();
    unsigned char reserved_4[0x120];
};

struct Interface124 {
    virtual void i0();
};

struct C_006A30F8 : B_00103CE8, Interface124 {
    virtual ~C_006A30F8();
    Handle group_128[8];
    unsigned char reserved_168[0x20];
    Handle group_188[16];
};

C_006A30F8::~C_006A30F8() {
    C_006A30F8 *self = this;
    if (self->group_188 != 0) {
        Handle *e = self->group_188 + 16;
    top1:
        if (self->group_188 != e) {
            e--;
            func_0020B3B8(e);
            goto top1;
        }
    }
    if (self->group_128 != 0) {
        Handle *e = self->group_128 + 8;
    top2:
        if (self->group_128 != e) {
            e--;
            func_0020B3B8(e);
            goto top2;
        }
    }
}
