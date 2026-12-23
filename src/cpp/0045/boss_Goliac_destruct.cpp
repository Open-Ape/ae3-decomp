#pragma interface
#include "common.h"

extern "C" void func_0023F9A0(void *) throw();
extern "C" void boss_bossBase_destruct_base(void *) throw();

struct Entry {
    s32 field_0;
    unsigned char item[0x3C];
};

struct boss_Goliac {
    virtual ~boss_Goliac();
    unsigned char reserved_4[0x12C];
    Entry entries_130[3];
};

boss_Goliac::~boss_Goliac() {
    boss_Goliac *self = this;
    if (self->entries_130 != 0) {
        Entry *e = self->entries_130 + 3;
    top:
        if (self->entries_130 != e) {
            e--;
            func_0023F9A0(e->item);
            goto top;
        }
    }
    boss_bossBase_destruct_base(self);
}
