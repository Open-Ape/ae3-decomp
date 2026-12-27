#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_show(s32, M2C_UNK);

/* Is called three seconds after the explosion; hides the elephant for good and marks it as finished. */
void Elephant_VanishContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    Puppet_show(M2C_FIELD(arg2, s32 *, 0x38), 0);
    M2C_FIELD(arg2, s8 *, 0x6EC) = 0;
    M2C_FIELD(arg2, s8 *, 0x6EE) = 1;
}
