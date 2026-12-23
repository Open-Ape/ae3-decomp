#pragma interface
#include "common.h"

extern "C" void boss_bossBase_destruct_base(void *) throw();

struct Item {
    virtual void v0();
    virtual void v1();
    virtual ~Item() throw();
    unsigned char reserved_4[0x4C];
};

struct boss_LiftField {
    virtual ~boss_LiftField();
    unsigned char reserved_4[0x14C];
    unsigned char items_150[9][0x50];
};

boss_LiftField::~boss_LiftField() {
    boss_LiftField *self = this;
    if (self->items_150 != 0) {
        Item *e = (Item *)self->items_150 + 9;
    top:
        if ((Item *)self->items_150 != e) {
            e--;
            e->~Item();
            goto top;
        }
    }
    boss_bossBase_destruct_base(self);
}
