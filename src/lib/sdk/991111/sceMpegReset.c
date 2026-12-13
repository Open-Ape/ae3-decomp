#include "common.h"
#include "m2c_macros.h"

void _clearEach(void *decoder);

s32 sceMpegReset(void *mpeg)
{
    void *decoder = M2C_FIELD(mpeg, void **, 0x40);

    M2C_FIELD(decoder, s32 *, 0x878) = 0;
    M2C_FIELD(decoder, s32 *, 0) = 0;
    M2C_FIELD(decoder, s32 *, 4) = 0;
    M2C_FIELD(decoder, s32 *, 8) = 0;
    M2C_FIELD(mpeg, s32 *, 8) = 0;
    M2C_FIELD(decoder, s32 *, 0xC0) = 0;
    M2C_FIELD(decoder, s32 *, 0x98) = -1;
    _clearEach(decoder);
    M2C_FIELD(decoder, s32 *, 0x128) = 0;
    M2C_FIELD(decoder, s32 *, 0x858) = 0;
    // Set bit 23 in the IPU control register.
    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & ~0x00800000U) | 0x00800000U;
    return 1;
}
