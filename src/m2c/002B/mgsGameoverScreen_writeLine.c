#include "common.h"
#include "m2c_macros.h"

/* Writes the two coloured end points of one line into the packet and returns the place behind them. */
void *mgsGameoverScreen_writeLine(void *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3)
{
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, s32 *, 0x10) = arg2;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, f32 *, 4) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x14) = 1.0f;
    M2C_FIELD(arg0, s16 *, 8) = (s16)(s32)((fparg0 + 2048.0f) * 16.0f);
    M2C_FIELD(arg0, s16 *, 0xA) = (s16)(s32)((fparg1 + 2048.0f) * 16.0f);
    M2C_FIELD(arg0, s16 *, 0x18) = (s16)(s32)((fparg2 + 2048.0f) * 16.0f);
    M2C_FIELD(arg0, s16 *, 0x1A) = (s16)(s32)((fparg3 + 2048.0f) * 16.0f);
    return arg0 + 0x20;
}
