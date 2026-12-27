#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_show(void *, s32);

/* Hides the loader and marks it for removal when the disappearance timer ends. */
void PowerLoader_VanishContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    Puppet_show(M2C_FIELD(arg2, void **, 0x30), 0);
    M2C_FIELD(arg2, s8 *, 0x6FC) = 0;
}
