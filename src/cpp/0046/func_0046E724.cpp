#include "common.h"

struct Obj_0046E724 {
    u8 pad0[0x58];
    s32 state;
    u8 pad5C[0x13C];
    s32 count;
};

extern "C" s32 D_0064991C;
extern "C" void func_001043E8(void *, s32, s32);

extern "C" void func_0046E724(Obj_0046E724 *self)
{
    if (self->state == 16) {
        if (D_0064991C == 5 && self->count < 5) {
            func_001043E8(self, 16, 1);
            self->count++;
        } else {
            func_001043E8(self, 18, 1);
            self->count = 0;
        }
    } else {
        func_001043E8(self, 16, 1);
        self->count = 0;
    }
}
