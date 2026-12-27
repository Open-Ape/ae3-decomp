#include "common.h"
#include "m2c_macros.h"

M2C_UNK PlayerStatus_reset();
s32 PlayerStatus_read();
M2C_UNK **getGameValues();
void gzinf_unpack(s32, s32, s32, s32);
s32 MemoryManager_allocate();
M2C_UNK MemoryManager_free();
M2C_UNK Variables_clear();
M2C_UNK Variables_read();
extern s32 playerStatus;
extern M2C_UNK D_006E9780;
extern M2C_UNK D_006E97A8;

/* Unpacks a loaded saved game and puts its contents into the status of the player and the named values of the game. */
void StatusMarshaler_apply(void *arg0) {
    M2C_UNK **var_s3;
    s32 *var_s1;
    s32 temp_v0;
    s32 var_s0;
    void *var_s2;

    var_s2 = arg0;
    var_s1 = &playerStatus;
    var_s1 = &playerStatus;
    var_s3 = getGameValues();
    temp_v0 = MemoryManager_allocate(0x10000, &D_006E97A8, &D_006E9780);
    var_s0 = temp_v0;
    gzinf_unpack(M2C_FIELD(var_s2, s32 *, 0), M2C_FIELD(var_s2, s32 *, 4), temp_v0, 0x10000);
    PlayerStatus_reset(&playerStatus);
    Variables_clear(var_s3);
    Variables_read(var_s3, var_s0 + PlayerStatus_read(&playerStatus, var_s0));
    MemoryManager_free(var_s0);
    return;
}
