#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_btk_Machine_dispatch();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* When knockback ends, requests impulse if the mode 2 hit flag is set and approach otherwise. */
void enemy_Butanko_DamageKnockbackContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    zak_btk_Machine_dispatch(arg2, (M2C_FIELD(arg2, u8 *, 0x7D0) != 0) ? 0xA : 2);
    return;
}
