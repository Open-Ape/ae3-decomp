#include "common.h"
#include "m2c_macros.h"

s32 EffectHandle_isAlive();
M2C_UNK EffectHandle_stop();

/* Ends the flame of one jet at once and forgets its state; called when the player leaves the robot. */
void RobotJet_stop(void *arg0) {
    void *var_s0;
    void *var_s1;

    var_s0 = arg0 + 0x60;
    var_s1 = arg0;
    if (EffectHandle_isAlive(var_s0) == 0) {
        goto block_2;
    }
    EffectHandle_stop(var_s0, 3);
    M2C_FIELD(var_s1, s32 *, 0x68) = -1;
    M2C_FIELD(var_s1, s32 *, 0x6C) = -1;
block_2:
    return;
}
