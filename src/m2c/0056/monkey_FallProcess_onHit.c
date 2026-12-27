#include "common.h"
#include "m2c_macros.h"

extern s32 monkey_FallProcess_Step_SeeStars[];

s32 monkey_FallProcess_onHit(void *self, s32 unused, const s128 *src)
{
    /* matching device: keep the comparison result in t4 through the short-circuit test. */
    register s32 match asm("t4") = 0;
    s32 first, accepted;
    void **other;

    __asm__("" : "+r"(match));
    first = M2C_FIELD(self, s32 *, 0xC);
    if (first == monkey_FallProcess_Step_SeeStars[0]) {
        if (M2C_FIELD(self, s32 *, 0x10) != monkey_FallProcess_Step_SeeStars[1]) {
            accepted = match & 0xFF;
            if (first != 0)
                goto check;
        }
        match = 1;
    }
    {
        /* matching device: use t7 for the masked comparison. */
        register s32 flag asm("t7") = match & 0xFF;
        __asm__("" : "+r"(flag));
        accepted = flag;
    }
check:
    if (accepted) {
        M2C_FIELD(self, _Bool *, 0x20) = 1;
        M2C_FIELD(self, s128 *, 0x30) = src[0];
        M2C_FIELD(self, s128 *, 0x40) = src[1];
        M2C_FIELD(self, s128 *, 0x50) = src[2];
        M2C_FIELD(self, s128 *, 0x60) = src[3];
        M2C_FIELD(self, s128 *, 0x70) = src[4];
        return 1;
    }
    other = M2C_FIELD(self, void ***, 0x14);
    return other == NULL ? 0 : M2C_FIELD(*other, s32 (**)(void **), 8)(other);
}
