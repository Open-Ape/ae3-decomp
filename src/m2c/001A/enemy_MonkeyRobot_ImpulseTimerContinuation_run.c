#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_show(void *, s32);
s32 Puppet_isShown(void *);

/* Toggles the robot's visibility while impulse timer repetitions remain and shows it on the last tick. */
void enemy_MonkeyRobot_ImpulseTimerContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    s32 var_a1;

    if (M2C_FIELD(arg2, s32 *, 0x708) != 0) {
        var_a1 = (Puppet_isShown(M2C_FIELD(arg2, void **, 0x48)) ^ 1) & 0xFF;
    } else {
        var_a1 = 1;
    }
    Puppet_show(M2C_FIELD(arg2, void **, 0x48), var_a1);
}
