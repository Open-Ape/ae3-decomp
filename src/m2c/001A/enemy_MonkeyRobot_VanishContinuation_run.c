#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_show(s32, M2C_UNK);

/* Hides the puppet and disables further robot updates when the disappearance timer expires. */
void enemy_MonkeyRobot_VanishContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    Puppet_show(M2C_FIELD(arg2, s32 *, 0x48), 0);
    M2C_FIELD(arg2, s8 *, 0x7D1) = 0;
}
