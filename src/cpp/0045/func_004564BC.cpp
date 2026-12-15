#pragma interface
#include "common.h"

extern "C" void func_0023F9A0(void *) throw();
extern "C" void func_00103CE8(void *) throw();

struct Entry {
    s32 field_0;
    unsigned char item[0x3C];
};

struct C_006A3E08 {
    virtual ~C_006A3E08();
    unsigned char reserved_4[0x12C];
    Entry entries_130[3];
};

C_006A3E08::~C_006A3E08() {
    C_006A3E08 *self = this;
    if (self->entries_130 != 0) {
        Entry *e = self->entries_130 + 3;
    top:
        if (self->entries_130 != e) {
            e--;
            func_0023F9A0(e->item);
            goto top;
        }
    }
    func_00103CE8(self);
}
