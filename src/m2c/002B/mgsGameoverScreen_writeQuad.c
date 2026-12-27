#include "common.h"
#include "m2c_macros.h"

/* Writes the four coloured corners of the glow beside a line and returns the place behind them. */
void *mgsGameoverScreen_writeQuad(void *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3, f32 fparg4, f32 fparg5, f32 fparg6, f32 fparg7) {
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = arg1;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = arg2;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = arg1;
    M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    M2C_FIELD(arg0, s16 *, 8) = (s16) (s32) ((fparg0 + 2048.0f) * 16.0f);
    M2C_FIELD(arg0, f32 *, 4) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x14) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x24) = 1.0f;
    M2C_FIELD(arg0, s16 *, 0xA) = (s16) (s32) ((fparg1 + 2048.0f) * 16.0f);
    M2C_FIELD(arg0, f32 *, 0x34) = 1.0f;
    M2C_FIELD(arg0, s16 *, 0x18) = (s16) (s32) ((fparg2 + 2048.0f) * 16.0f);
    M2C_FIELD(arg0, s16 *, 0x1A) = (s16) (s32) ((fparg3 + 2048.0f) * 16.0f);
    M2C_FIELD(arg0, s16 *, 0x28) = (s16) (s32) ((fparg4 + 2048.0f) * 16.0f);
    M2C_FIELD(arg0, s16 *, 0x2A) = (s16) (s32) ((fparg5 + 2048.0f) * 16.0f);
    M2C_FIELD(arg0, s16 *, 0x38) = (s16) (s32) ((fparg6 + 2048.0f) * 16.0f);
    M2C_FIELD(arg0, s16 *, 0x3A) = (s16) (s32) ((fparg7 + 2048.0f) * 16.0f);
    return arg0 + 0x40;
}
