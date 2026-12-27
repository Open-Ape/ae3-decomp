#include "common.h"
#include "m2c_macros.h"

void *castKeeper_getMotionName(void *, void *, unsigned int);
M2C_UNK Puppet_applyMotions(s32);
s32 Puppet_setMotion(s32, void *, s32, s32, f32);
f32 Puppet_getMotionLength(s32, M2C_UNK, M2C_UNK);

/* Starts the motion with this number for an actor and returns its length in seconds, or 0 if the slot is empty. */
f32 castKeeper_playMotion(void *arg0, s32 arg1, u32 arg2) {
    u8 sp[32];
    f32 var_f0;
    s32 temp_s0;

    var_f0 = 0.0f;
    temp_s0 = M2C_FIELD(((arg1 * 0x10) + arg0), s32 *, 0xC);
    if (temp_s0 != 0) {
        castKeeper_getMotionName(sp, arg0, arg2);
        if (Puppet_setMotion(temp_s0, sp, 0, 0, 1.0f) != 0) {
            Puppet_applyMotions(temp_s0);
        }
        var_f0 = Puppet_getMotionLength(temp_s0, 0, 0);
    }
    return var_f0;
}
