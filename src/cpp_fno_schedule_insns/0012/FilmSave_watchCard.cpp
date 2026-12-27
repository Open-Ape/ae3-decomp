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
extern "C" void MemoryCard_construct(Inst_001238A4 *);
extern "C" void MemoryCard_update(Inst_001238A4 *);

static inline Inst_001238A4 *Get()
{
    if (!D_0072C798) {
        MemoryCard_construct(&D_00771530);
        D_0072C798 = 1;
    }
    return &D_00771530;
}

/* Looks at the memory card in every picture while a film list is open and remembers when it was changed or taken out. */
extern "C" void FilmSave_watchCard(Self_001238A4 *self)
{
    MemoryCard_update(Get());
    if (Get()->unk34 != 2 || Get()->unk28 != 0) {
        self->unk14 = true;
    }
}
