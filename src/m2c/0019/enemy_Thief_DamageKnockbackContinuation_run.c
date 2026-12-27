#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* When the knockback ends, requests flight if the thief has already robbed the player and approach otherwise. */
void enemy_Thief_DamageKnockbackContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    zak_dro_Machine_dispatch(arg2, (M2C_FIELD(arg2, u8 *, 0x761) != 0) ? 8 : 2);
    return;
}
