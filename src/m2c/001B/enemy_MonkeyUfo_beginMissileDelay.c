#include "common.h"
#include "m2c_macros.h"

M2C_UNK enemy_ActionMachine_dispatch(void *, M2C_UNK);
extern M2C_UNK enemy_MonkeyUfo_MissileTimerContinuation_vtable;
extern s8 D_007350D0;
extern M2C_UNK *D_007350D8;

/* Starts a tenth-of-a-second delay before the missile firing attempt. */
void enemy_MonkeyUfo_beginMissileDelay(void *arg0) {
    if (D_007350D0 == 0) {
        D_007350D0 = 1;
        D_007350D8 = &enemy_MonkeyUfo_MissileTimerContinuation_vtable;
    }
    M2C_FIELD(arg0, f32 *, 0x640) = 0.1f;
    M2C_FIELD(arg0, s32 *, 0x644) = 1;
    M2C_FIELD(arg0, f32 *, 0x63C) = 0.1f;
    M2C_FIELD(arg0, M2C_UNK ***, 0x650) = &D_007350D8;
    enemy_ActionMachine_dispatch(arg0 + 0x654, 3);
}
