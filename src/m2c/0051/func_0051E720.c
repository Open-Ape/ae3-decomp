#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} Slot_0051E720;

typedef struct {
    u8 pad0[0x1C0];
    s64 unk1C0;
    s64 unk1C8;
    s64 unk1D0;
    Slot_0051E720 slots[8];
} Obj_0051E720;

s64 func_00283F24(void);
s64 func_00283F34(void);
s64 func_00283F44(void);
void func_00285000(void *p, s64 a1, s64 a2, s64 a3, s64 a4, s64 a5, s64 a6);
void func_00285140(void *p, u32 a1, s32 a2, u64 a3, u32 a4);
void FlushCache(s32);

void func_0051E720(Obj_0051E720 *self, s32 a1, s32 a2, s32 a3, s32 a4)
{
    s32 i;

    self->unk1C8 = func_00283F24();
    self->unk1C0 = func_00283F34();
    self->unk1D0 = func_00283F44();
    func_00285000(self, a1, a2, a3, a4, self->unk1C8, self->unk1D0);
    func_00285140((u8 *)self + 0xE0, a1, a2, self->unk1C0, self->unk1C8);
    FlushCache(0);
    for (i = 0; i < 8; i++) {
        self->slots[i].a = 0;
    }
}
