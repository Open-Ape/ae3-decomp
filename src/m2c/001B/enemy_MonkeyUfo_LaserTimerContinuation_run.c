#include "common.h"
#include "m2c_macros.h"

M2C_UNK enemyEffect_stop();
extern M2C_UNK enemy_MonkeyUfo_LaserCloseAnimContinuation_vtable;
extern M2C_UNK D_00734D80;
extern s8 D_007350E0;
extern M2C_UNK *D_007351D0;

/* On the last laser timer tick, the UFO stops the gun effect, switches off the beam and starts closing the hatch. */
void enemy_MonkeyUfo_LaserTimerContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    if (M2C_FIELD(arg2, s32 *, 0x654) == 0) {
        if (D_007350E0 == 0) {
            D_007351D0 = &enemy_MonkeyUfo_LaserCloseAnimContinuation_vtable;
            D_007350E0 = 1;
        }
        enemyEffect_stop(arg2 + 0x1950);
        M2C_FIELD(arg2, s32 *, 0x5EC) = 0;
        M2C_FIELD(arg2, s8 *, 0x5F0) = 0;
        M2C_FIELD(arg2, M2C_UNK **, 0x5E4) = &D_00734D80;
        M2C_FIELD(arg2, s8 *, 0x5F2) = 0;
        M2C_FIELD(arg2, M2C_UNK ***, 0x5FC) = &D_007351D0;
        enemy_ActionMachine_dispatch(arg2 + 0x608, 3);
        M2C_FIELD(arg2, s8 *, 0xBF8) = 0;
    }
}
