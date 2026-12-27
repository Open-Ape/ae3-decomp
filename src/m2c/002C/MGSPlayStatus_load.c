#include "common.h"
#include "m2c_macros.h"

s32 mgsPlayStatus_getPlayerStatus();
s32 mgsPlayStatus_getPlayTime();
s32 mgsPlayStatus_getClearCount();

/* Fills the record from the game values: ammunition of three weapons, health, time and finished games; starts with 15
 * shots and 10 health if nothing is saved. */
void MGSPlayStatus_load(void *arg0) {
    s32 temp_s0;

    temp_s0 = mgsPlayStatus_getPlayerStatus();
    M2C_FIELD(arg0, s32 *, 8) = mgsPlayStatus_getPlayTime();
    M2C_FIELD(arg0, s32 *, 0x28) = mgsPlayStatus_getClearCount();
    if (temp_s0 != 0) {
        M2C_FIELD(arg0, s32 *, 0x10) = (s32) ((temp_s0 >> 8) & 0xFF);
        M2C_FIELD(arg0, s32 *, 0x14) = (s32) ((temp_s0 >> 0x10) & 0xFF);
        M2C_FIELD(arg0, u32 *, 0x18) = (u32) ((u32) temp_s0 >> 0x18);
        M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (temp_s0 & 0xF);
    } else {
        M2C_FIELD(arg0, s32 *, 4) = 0;
        M2C_FIELD(arg0, s32 *, 0x10) = 0xF;
        M2C_FIELD(arg0, s32 *, 0x14) = 0;
        M2C_FIELD(arg0, u32 *, 0x18) = 0U;
        M2C_FIELD(arg0, s32 *, 0x1C) = 0xA;
        M2C_FIELD(arg0, s32 *, 0x20) = 0;
    }
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
}
