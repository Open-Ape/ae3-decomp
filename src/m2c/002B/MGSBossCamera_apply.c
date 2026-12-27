#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsCamera_setEye();
M2C_UNK mgsCamera_setLookAt();

/* Puts the boss camera at the calculated place at once; used when a boss fight begins. */
void MGSBossCamera_apply(void *arg0, s128 *arg1) {
    mgsCamera_setEye(arg1, M2C_FIELD(arg0, s128 *, 0));
    mgsCamera_setLookAt(arg1, M2C_FIELD(arg0, s128 *, 0x10));
}
