#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_show(void *, s32);
s32 Puppet_isShown(void *);

/* Toggles the loader's visibility while the damage timer has repeats left, restores it on the last tick and matches
 * any rider to it. */
void PowerLoader_DamageTimerContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    s32 var_a1;
    void *temp_s0;

    if (M2C_FIELD(arg2, s32 *, 0x608) != 0) {
        var_a1 = (Puppet_isShown(M2C_FIELD(arg2, void **, 0x30)) ^ 1) & 0xFF;
    } else {
        var_a1 = 1;
    }
    Puppet_show(M2C_FIELD(arg2, void **, 0x30), var_a1);
    if (M2C_FIELD(arg2, s32 *, 0x6E8) == 0) {
        return;
    }
    temp_s0 = M2C_FIELD(arg2, void **, 0x8F8);
    Puppet_show(temp_s0, Puppet_isShown(M2C_FIELD(arg2, void **, 0x30)));
}
