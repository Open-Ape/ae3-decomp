#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/ShieldRobot.h"

M2C_UNK enemy_ActionMachine_dispatch(void *, M2C_UNK);
extern M2C_UNK ShieldRobot_DestructionTimerContinuation_vtable;
/* The guard byte of D_00734078. In the US and European versions it sits at the address $gp holds and has that name; in
   the Japanese version the two are apart. */
#ifdef VERSION_SCPS_15096
extern s8 D_JP_00710560;
#define GUARD D_JP_00710560
#else
extern s8 D_00734070;
#define GUARD D_00734070
#endif
extern M2C_UNK *D_00734078;

/* Starts a 0.1-second timer with a count of one for the robot's destruction effects. */
s32 ShieldRobot_enterDestruction(ShieldRobot *self) {
    if (GUARD == 0) {
        GUARD = 1;
        D_00734078 = &ShieldRobot_DestructionTimerContinuation_vtable;
    }
    self->unknown_5F4 = 0.1f;
    self->unknown_5F8 = 1;
    self->unknown_5F0 = 0.1f;
    *(M2C_UNK ***)&self->fourth = &D_00734078;
    enemy_ActionMachine_dispatch(&self->fourthSteps, 3);
    return 0;
}
