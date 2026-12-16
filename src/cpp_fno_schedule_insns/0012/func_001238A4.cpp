/* matching device: -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"

struct Inst_001238A4 {
    u8 pad0[0x28];
    s32 unk28;
    u8 pad2C[0x34 - 0x2C];
    s32 unk34;
};
struct Self_001238A4 {
    u8 pad0[0x14];
    bool unk14;
};

extern "C" s8 D_0072C798;
extern "C" Inst_001238A4 D_00771530;
extern "C" void func_002565D8(Inst_001238A4 *);
extern "C" void func_00256640(Inst_001238A4 *);

static inline Inst_001238A4 *Get()
{
    if (!D_0072C798) {
        func_002565D8(&D_00771530);
        D_0072C798 = 1;
    }
    return &D_00771530;
}

extern "C" void func_001238A4(Self_001238A4 *self)
{
    func_00256640(Get());
    if (Get()->unk34 != 2 || Get()->unk28 != 0) {
        self->unk14 = true;
    }
}
