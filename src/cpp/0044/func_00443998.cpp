#include "common.h"

struct Part_00443998 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Enable(s32);
};

struct Item_00443998 {
    virtual void v0();
    virtual void v1();
    virtual Part_00443998 *Find(u128);
};

struct Obj_00443998 {
    u8 pad0[0x24C];
    s32 limit;
    u8 pad250[0x10];
    f32 f260;
};

extern "C" u128 D_006B8BA0;
extern "C" s32 func_001815AC(Obj_00443998 *);
extern "C" Item_00443998 *func_00443A30(Obj_00443998 *);
extern "C" void func_0044C36C(Obj_00443998 *, Item_00443998 *, f32);

extern "C" bool func_00443998(Obj_00443998 *self)
{
    if (!(func_001815AC(self) < self->limit)) {
        return false;
    }
    Item_00443998 *item = func_00443A30(self);
    if (item == 0) {
        return false;
    }
    item->Find(D_006B8BA0)->Enable(1);
    func_0044C36C(self, item, self->f260);
    return true;
}
