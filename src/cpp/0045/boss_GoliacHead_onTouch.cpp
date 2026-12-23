#include "common.h"

struct Sub_00455424 {
    u8 pad0[0x190];
    bool b190;
};

struct boss_GoliacHead {
    u8 pad0[0x4C];
    u32 state;
    u8 pad50[0x170];
    Sub_00455424 *sub;
    bool IsIdle() { return state < 2; }
};

extern "C" s32 isPlayer(void *);
extern "C" void func_001043E8(void *, s32, s32);
extern "C" void func_003647B8();

extern "C" void boss_GoliacHead_onTouch(boss_GoliacHead *self, void *arg)
{
    if (self->IsIdle()) {
        if (isPlayer(arg) != 0 && self->sub != 0 && self->sub->b190) {
            func_001043E8(self->sub, 2, 1);
            func_001043E8(self, 0, 1);
            func_003647B8();
        }
    }
}
