#pragma interface
#include "common.h"

extern "C" void func_00103CE8(void *) throw();

struct Item {
    virtual void v0();
    virtual void v1();
    virtual ~Item() throw();
    unsigned char reserved_4[0x4C];
};

struct C_006A4EA8 {
    virtual ~C_006A4EA8();
    unsigned char reserved_4[0x14C];
    unsigned char items_150[9][0x50];
};

C_006A4EA8::~C_006A4EA8() {
    C_006A4EA8 *self = this;
    if (self->items_150 != 0) {
        Item *e = (Item *)self->items_150 + 9;
    top:
        if ((Item *)self->items_150 != e) {
            e--;
            e->~Item();
            goto top;
        }
    }
    func_00103CE8(self);
}
