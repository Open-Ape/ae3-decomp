#include "common.h"

/* Request fields inferred from the slot check and 16 by 16 block count. */
typedef struct {
    s32 field0, id, slot, width, height;
    u8 done, convert;
} Request;
typedef union { u64 half[2]; u128 packed; } Limit;

extern u64 D_007090B8;
s32 func_001013EC(s32);
s32 func_00101334(s32);
s32 *func_0028A31C(void);
s32 func_0028A4B0(s32 **, s32);
void func_0028A464(s32 **, s32, s32);
void func_001003A8(u128 *, const u128 *, s32, u128);

void func_00319B50(Request *self)
{
    if (self->slot < 0 || !func_001013EC(self->slot))
        return;

    if (self->convert) {
        s32 **manager = (s32 **)func_0028A31C();
        u128 *buf = (u128 *)((u32)func_0028A4B0(manager, self->id) | 0x20000000);
        s32 blocks = (self->width / 16) * (self->height / 16);
        Limit limit;
        limit.half[0] = limit.half[1] = D_007090B8;
        func_001003A8(buf, buf, blocks * 0x180, limit.packed);
        func_0028A464(manager, self->id, 0);
    }
    func_00101334(self->slot);
    self->done = 1;
    self->slot = -1;
}
