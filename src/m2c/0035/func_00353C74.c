#include "common.h"

void func_00346380(s32, s32, u128);

extern s64 D_006A2F28;

static inline s64 NextSerial(void)
{
    return D_006A2F28++;
}

typedef struct {
    s32 f0;
    u8 pad4[0x7C];
    u128 q80;
    u8 pad90[0x20];
    s64 serial;
    u8 padB8[0x11C - 0xB8];
    s32 f11C;
} Object;

void func_00353C74(Object *self)
{
    self->serial = NextSerial();
    func_00346380(self->f0, self->f11C, self->q80);
}

