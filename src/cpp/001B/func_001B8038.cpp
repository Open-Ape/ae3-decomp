#include "common.h"

struct Obj_1B8038;
typedef s32 (*Fn_1B8038)(Obj_1B8038 *, void *, void *);
typedef s32 (*Fn2_1B8038)(Obj_1B8038 *, void *);
struct Obj_1B8038 {
    Fn_1B8038 *vt;
};
struct Msg_1B8038 {
    void *arg;
    Obj_1B8038 *target;
};
struct Slot_1B8038 {
    Obj_1B8038 *obj;
    u8 pad[8];
};
struct Self_1B8038 {
    u8 pad[0x28];
    void *p28;
    u8 pad2C[0xEF0 - 0x2C];
    Obj_1B8038 *ctrl;
    u8 padEF4[0xFC0 - 0xEF4];
    Slot_1B8038 slots[2];
};
extern "C" const u8 D_006ACE18[];
struct Cb_1B8038 {
    const void *vt;
    Self_1B8038 *self;
};

extern "C" void func_002771C4(void *, Cb_1B8038 *);

extern "C" s32 func_001B8038(Self_1B8038 *self, Msg_1B8038 *msg)
{
    s32 i;
    msg->target->vt[5](msg->target, msg, msg->arg);

    const void *table = D_006ACE18;
    void *receiver = self->p28;
    Cb_1B8038 cb;
    /* matching device: write both callback fields before moving its address to a1. */
    asm("sw %2,%0\n\tsw %3,%1"
        : "=m"(cb.self), "=m"(cb.vt) : "r"(self), "r"(table) : "a1");
    func_002771C4(receiver, &cb);

    ((Fn2_1B8038)self->ctrl->vt[24])(self->ctrl, &self->ctrl);
    for (i = 0; i < 2; i++) {
        Slot_1B8038 *slot = &self->slots[i];
        ((Fn2_1B8038)slot->obj->vt[14])(slot->obj, slot);
    }
    return 0;
}
