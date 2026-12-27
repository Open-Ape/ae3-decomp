#include "common.h"
#include "m2c_macros.h"

M2C_UNK GroundEnemy_processMotionCommand(s32, s32, s32);

/* Hands the command words of a motion to the ground enemy, which carries them out. */
void GroundCommands_onSignal(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    GroundEnemy_processMotionCommand(M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 8), arg2, arg3);
}
