#include "common.h"
#include "m2c_macros.h"

M2C_UNK EnemyGenerator_setProfile(void *, s32);

/* Chooses the row of genprof.exdb that says which robots the flying machine produces; called while the stage sets its
 * options. */
void SkyGenerator_setProfile(s32 arg0, s32 arg1) {
    EnemyGenerator_setProfile(arg0 + 0x7B8, arg1);
}
