#include "common.h"

struct List_001631DC {
    List_001631DC *next;
};
struct Info_001631DC {
    u8 pad0[0x3C];
    f32 unk3C;
};
struct Sub_001631DC {
    u8 pad0[0x1];
};
struct Obj_001631DC {
    u8 pad0[0x4];
    Info_001631DC *unk4;
    u8 pad1[0x10 - 0x8];
    f32 unk10;
    List_001631DC **unk14;
    u8 pad2[0xA0 - 0x18];
    Sub_001631DC unkA0;

    f32 ratio()
    {
        if (unk4->unk3C == 0.0f) {
            return 0.0f;
        }
        return unk10 / unk4->unk3C;
    }
};

extern "C" void func_0016E788(Sub_001631DC *, f32);

extern "C" s32 func_001631DC(Obj_001631DC *self)
{
    if (self->ratio() < 1.0f) {
        func_0016E788(&self->unkA0, self->ratio());
        return 0;
    }
    List_001631DC *h = *self->unk14;
    return h->next == h ? 2 : 1;
}
