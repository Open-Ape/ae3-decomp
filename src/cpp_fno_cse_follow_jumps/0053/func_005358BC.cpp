/* matching device: -fno-cse-follow-jumps preserves the instruction order. */
#include "common.h"

struct Slot_005358BC {
    u8 raw[0x18];
};

struct Obj_005358BC {
    u8 pad0[0x64];
    Slot_005358BC slots[2];
    s32 cur;
    s32 next;
};

extern "C" s32 func_00319C80(void *, s32 *, s32 *);
extern "C" s32 func_003199F8(Slot_005358BC *, void *);

extern "C" s32 func_005358BC(Obj_005358BC *self, void *arg)
{
    s32 a, b;
    s32 r = 0;
    if (self->cur == self->next) {
        if (func_00319C80(arg, &a, &b) == 1) {
            s32 n = self->cur ^ 1;
            self->next = n;
            r = func_003199F8(&self->slots[n], arg);
        } else {
            r = 0;
        }
    }
    return r;
}
