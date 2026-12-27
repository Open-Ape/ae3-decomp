#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsPlayStatus_setPlayerStatus();
M2C_UNK mgsPlayStatus_setPlayTime();

/* Packs ammunition, health and weapon of the player into one number and writes it with the playing time to the game
 * values. */
void MGSPlayStatus_store(void *arg0) {
    mgsPlayStatus_setPlayerStatus(M2C_FIELD(arg0, s32 *, 0x1C) | (M2C_FIELD(arg0, s32 *, 0x10) << 8) | ((M2C_FIELD(arg0, s32 *, 0x14) << 0x10) | (M2C_FIELD(arg0, s32 *, 0x20) * 0x10)) | (M2C_FIELD(arg0, s32 *, 0x18) << 0x18));
    mgsPlayStatus_setPlayTime(M2C_FIELD(arg0, s32 *, 8));
}
