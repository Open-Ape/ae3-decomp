#include "common.h"

struct Item_001867A8 {
    u8 pad[0x40];
};
struct Node_001867A8 {
    u8 pad0[0x10];
    u8 head[0x30];
    s32 idx[3];
    u8 pad4C[0x50 - 0x4C];
    Item_001867A8 items[1];
};

extern "C" s32 func_001866C0(Node_001867A8 *, void *, void *, s32 *);

extern "C" s32 func_001867A8(Node_001867A8 *self, void *arg)
{
    s32 mask;
    s32 sub;
    s32 r = func_001866C0(self, arg, self->head, &mask);
    if (r != 0) {
        return r;
    }
    for (s32 i = 0; i < 3; i++) {
        if ((bool)(mask & 1)) {
            r |= func_001866C0(self, arg, &self->items[self->idx[i]], &sub);
        }
        mask >>= 1;
    }
    return r ? 7 : 0;
}
