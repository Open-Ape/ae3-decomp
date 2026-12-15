#pragma interface
#include "common.h"

extern "C" void func_0010D608(void *) throw();
extern "C" void func_00103CE8(void *) throw();

struct Panel {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~Panel() throw();
    unsigned char reserved_4[0xDC];
};

struct C_006A5570 {
    virtual ~C_006A5570();
    unsigned char reserved_4[0x14C];
    unsigned char panels_150[3][0xE0];
    unsigned char slot_3F0[0x80];
    unsigned char slot_470[0x80];
};

C_006A5570::~C_006A5570() {
    C_006A5570 *self = this;
    func_0010D608(self->slot_470);
    func_0010D608(self->slot_3F0);
    if ((Panel *)self->panels_150 != 0) {
        Panel *e = (Panel *)self->panels_150 + 3;
    top:
        if ((Panel *)self->panels_150 != e) {
            e--;
            e->~Panel();
            goto top;
        }
    }
    func_00103CE8(self);
}
