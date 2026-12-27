#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_setOptions(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
extern M2C_UNK D_00732E40;

/* Applies the end option to the puppet when the escape movement finishes. */
void enemy_Thief_EscapeMoveContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    Puppet_setOptions(M2C_FIELD(arg2, void **, 0x3C), &D_00732E40, 0, 0);
}
