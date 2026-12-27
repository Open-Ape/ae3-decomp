#include "common.h"
#include "m2c_macros.h"

M2C_UNK enemy_ActionMachine_dispatch(void *, M2C_UNK);
M2C_UNK enemyEffect_updateMatrix(void *, s32);
s32 Puppet_getMatrix(s32);
M2C_UNK Puppet_setOptions(void *, void *, M2C_UNK, M2C_UNK);
f32 fmodf(f32, f32);
s128 PowerLoader_getPlayerPoint(void *);
extern f32 game_pictureTime;
extern M2C_UNK D_00733950;

/* Spins four turns per second towards the player with a running effect; after two seconds switches to the dizzy motion
 * and requests completion of move and spin. */
s32 PowerLoaderSpinHammer_updateBusy(void *arg0, void *arg1) {
    void *temp_s0;
    void *temp_s0_2;

    temp_s0 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(temp_s0, f32 *, 0x704) = fmodf(M2C_FIELD(arg0, f32 *, 8) * 25.132742f, 6.2831855f);
    temp_s0_2 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) + game_pictureTime);
    M2C_FIELD(temp_s0_2, s128 *, 0x6D0) = PowerLoader_getPlayerPoint(temp_s0_2 + 0x10);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) (M2C_FIELD(arg0, f32 *, 0xC) + game_pictureTime);
    if (M2C_FIELD(arg0, f32 *, 8) >= 2.0f) {
        Puppet_setOptions(M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x30), &D_00733950, 0, 0);
        enemy_ActionMachine_dispatch(M2C_FIELD(arg0, void **, 4) + 0x474, 2);
        enemy_ActionMachine_dispatch(arg1, 2);
    } else {
        enemyEffect_updateMatrix(M2C_FIELD(arg0, void **, 4) + 0x2FF0, Puppet_getMatrix((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x30)));
    }
    return 0;
}
