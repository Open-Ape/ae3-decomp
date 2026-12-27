#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_ape_ufo_Machine_dispatch(void *, M2C_UNK);
M2C_UNK enemy_MonkeyUfo_fireWeapon(s32, s32);

/* Attempts to fire the selected weapon on each missile timer tick and requests idle when no repetitions remain. */
void enemy_MonkeyUfo_MissileTimerContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    enemy_MonkeyUfo_fireWeapon(arg2 + 0x10, M2C_FIELD(arg2, s32 *, 0x700));
    if (M2C_FIELD(arg2, s32 *, 0x654) == 0) {
        zak_ape_ufo_Machine_dispatch(arg2, 5);
    }
}
