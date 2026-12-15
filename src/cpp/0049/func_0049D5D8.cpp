#pragma interface
#include "common.h"

extern "C" char D_006A5D98[];

struct Item0 {
    virtual ~Item0() throw();
    unsigned char reserved_4[0x13C];
};

struct Item1 {
    virtual ~Item1() throw();
    unsigned char reserved_4[0x4C];
};

struct C_006A5D30 {
    virtual ~C_006A5D30();
    unsigned char reserved_4[0x3C];
    unsigned char items_40[4][0x50];
    unsigned char items_180[1][0x140];
};

C_006A5D30::~C_006A5D30() {
    C_006A5D30 *self = this;
    if ((Item0 *)self->items_180 != 0) {
        Item0 *e = (Item0 *)self->items_180 + 1;
    top0:
        if ((Item0 *)self->items_180 != e) {
            e--;
            e->~Item0();
            goto top0;
        }
    }
    if ((Item1 *)self->items_40 != 0) {
        Item1 *e = (Item1 *)self->items_40 + 4;
    top1:
        if ((Item1 *)self->items_40 != e) {
            e--;
            e->~Item1();
            goto top1;
        }
    }
    *(void **)self = D_006A5D98;
}
