#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_show(s32, M2C_UNK);

/* Three seconds after the explosion, the UFO hides its model and clears the flag that keeps its entity alive. */
void enemy_MonkeyUfo_VanishContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    Puppet_show(M2C_FIELD(arg2, s32 *, 0x34), 0);
    M2C_FIELD(arg2, s8 *, 0x712) = 0;
}
