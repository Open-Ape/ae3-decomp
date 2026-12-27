#include "common.h"

void PlayerBody_warnMonkeys(s32, s32, u128);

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

/* Assigns a new attack number to the swing and warns nearby monkeys when a warning area is configured. */
void Swing_renewSerial(Object *self)
{
    self->serial = NextSerial();
    PlayerBody_warnMonkeys(self->f0, self->f11C, self->q80);
}

