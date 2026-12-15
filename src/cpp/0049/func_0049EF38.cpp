#pragma interface
#include "common.h"

extern "C" {
extern char D_006A5D98[];
void func_0049D1E0(void *) throw();
}

struct Item {
    virtual ~Item() throw();
    unsigned char reserved_4[0x3C];
};

struct C_006A5EC0 {
    virtual ~C_006A5EC0();
    unsigned char reserved_4[0x3C];
    unsigned char items_40[3][0x40];
    unsigned char member_100[0x40];
};

C_006A5EC0::~C_006A5EC0() {
    C_006A5EC0 *self = this;
    func_0049D1E0(self->member_100);
    if ((Item *)self->items_40 != 0) {
        Item *e = (Item *)self->items_40 + 3;
    top:
        if ((Item *)self->items_40 != e) {
            e--;
            e->~Item();
            goto top;
        }
    }
    *(void **)self = D_006A5D98;
}
