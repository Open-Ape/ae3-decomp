#include "common.h"

struct Obj_00164FA4 {
    u8 pad0[0xB0];
    u8 state;
};
struct Entry_00164FA4 {
    Obj_00164FA4 *obj;
    s32 unk4;
};
struct Table_00164FA4 {
    Entry_00164FA4 *entries;
};
struct Mgr_00164FA4 {
    Table_00164FA4 *table;
};

extern "C" bool D_0063D575;
extern "C" void func_00164084(Obj_00164FA4 *, f32);
extern "C" void func_00164CEC(Mgr_00164FA4 *, u16);

extern "C" void func_00164FA4(Mgr_00164FA4 *self)
{
    if (!D_0063D575) {
        s32 i;
        for (i = 0; i < 0x80; i++) {
            Obj_00164FA4 *o = self->table->entries[i].obj;
            if (o != 0) {
                func_00164084(o, 1.0f);
            }
        }
        for (i = 0; i < 0x80; i++) {
            Obj_00164FA4 *o = self->table->entries[i].obj;
            if (o != 0 && o->state == 2) {
                func_00164CEC(self, i);
            }
        }
    }
}
