#include "common.h"
#include "m2c_macros.h"

s32 PlayerBody_hasInput(void *, s32);

s32 PlayerBody_wantsStandSwing(void *self)
{
    /* matching device: use a distinct exit for the failed call so later tests can share the restore. */
    if (PlayerBody_hasInput(self, 5) == 0)
        goto failed;

    /* matching device: separate the receiver test from the call's failure path. */
    __asm__("" : "+r"(self));
    /* matching device: keep the zero assignment in the first branch's delay slot. */
    while (0) {}
    if (!M2C_FIELD(self, u8 *, 0x850)) {
        s32 state = M2C_FIELD(self, s32 *, 0x84C);
        if (state == 0 || state == 5)
            return 1;
    }
    return 0;
failed:
    return 0;
}
