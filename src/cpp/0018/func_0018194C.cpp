#include "common.h"

struct Owner_0018194C {
    u8 pad0[0x20];
    u8 unk20[0x68 - 0x20];
    f32 unk68;
    u8 pad6C[0x74 - 0x6C];
    f32 unk74;
};
struct Timer_0018194C;
struct Listener_0018194C {
    virtual void notify(Timer_0018194C *, void *, u8, bool);
};
struct Timer_0018194C {
    Owner_0018194C *owner;
    Listener_0018194C *listener;
    u8 pad8[0x10 - 0x8];
    s32 count;
    s32 time;
    bool unk18;
    u8 unk19;
};

extern "C" f32 D_00635484;

extern "C" void func_0018194C(Timer_0018194C *self, u8 v)
{
    self->unk19 = v;
    if (self->listener != 0) {
        self->listener->notify(self, self->owner->unk20, v, self->count == 1);
    }
    {
        s32 *out = &self->time;
        f32 k = D_00635484;
        *out = (s32)(((--self->count == 0) ? self->owner->unk74 : self->owner->unk68) * k);
    }
    if (self->count == 0 && self->unk18) {
        self->time = -1;
    }
}
