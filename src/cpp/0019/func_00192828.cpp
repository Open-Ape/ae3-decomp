#include "common.h"

struct Vec_00192828 {
    u128 q;
    Vec_00192828(u128 v) : q(v) {}
    Vec_00192828(const Vec_00192828 &o) : q(o.q) {}
};
struct Body_00192828 {
    u8 pad0[0x40];
    Vec_00192828 pos;
    Vec_00192828 rot;
};
struct Sub_00192828 {
    u8 pad[0x1];
};
struct Obj_00192828 {
    u8 pad0[0x2C];
    Body_00192828 *body;
    u8 pad1[0x6BC - 0x30];
    Sub_00192828 sub;
    u8 pad2[0x6D8 - 0x6BD];
    bool unk6D8;
    bool unk6D9;
    u8 pad3[0x6F4 - 0x6DA];
    void *unk6F4;
    u8 pad4[0x700 - 0x6F8];
    u128 unk700;
};

extern "C" u8 D_006354E9;
extern "C" u8 D_006354E0;
extern "C" u128 func_00235940(void *, u128);
extern "C" void func_00184520(Sub_00192828 *, Vec_00192828, Vec_00192828, Vec_00192828);

extern "C" s32 func_00192828(Obj_00192828 *self)
{
    Sub_00192828 *sub = &self->sub;
    self->unk700 = func_00235940(self->unk6F4, self->body->pos.q);
    bool flag = false;
    if (D_006354E9) {
        flag = !D_006354E0;
    }
    self->unk6D8 = flag;
    void *h = self->unk6F4;
    self->unk6D9 = true;
    func_00184520(sub, self->body->pos, self->body->rot,
                  Vec_00192828(func_00235940(h, self->body->pos.q)));
    return 0;
}
